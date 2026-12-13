# Modern C++23 & CMake 4.5 Project Architecture Guide

A complete reference covering modern CMake 4.5 target management (`FILE_SET HEADERS`), clean project directory architecture, exception-free Boost integration (`sandbox_shared`), automated Git submodule GoogleTest builds, compiler warnings/sanitizers, `CMakePresets.json`, and LazyVim/Neovim tooling (`clangd`, `clang-format`, `clang-tidy`).

---

## 2. Project Directory Architecture

Using `include/<project_name>/` isolates public/shared headers so `#include <sandbox/shared.h>` works cleanly without exposing root or build folders to the compiler's `-I` search path. Meanwhile, keeping `.cpp` files strictly inside `src/` (never inside `include/`) preserves a clean boundary between headers and compiled translation units.

```text
sandbox/
├── .clang-format                 # C++23 formatting & include-sorting rules
├── .clang-tidy                   # Static analysis rules (scoped to include/ & src/)
├── .gitignore                    # Ignores build/, compile_commands.json, .cache/
├── CMakeLists.txt                # Root project, warnings, -fno-exceptions, sanitizers, CTest
├── CMakePresets.json             # debug & release build/test profiles
├── compile_commands.json         # Symlink -> build/debug/compile_commands.json (for Neovim)
├── external/
│   └── googletest/               # Git submodule (auto-initialized by CMake if empty)
├── include/
│   └── sandbox/
│       └── shared.h              # Foundation header -> #include <sandbox/shared.h>
├── src/
│   ├── CMakeLists.txt            # sandbox_shared, sandbox_lib, and sandbox_main
│   ├── shared.cpp                # boost::throw_exception + shared definitions
│   ├── base.h                    # Internal header -> #include "base.h"
│   ├── base.cpp                  # Core domain implementation
│   └── main.cpp                  # Thin executable entry point
└── tests/
    ├── CMakeLists.txt            # Submodule check + GoogleTest integration
    └── test_base.cpp             # Unit tests linking against sandbox_lib
```

### Target Dependency Graph

```text
sandbox_options (INTERFACE: C++23 warnings, -fno-exceptions, BOOST_NO_EXCEPTIONS, sanitizers)
       │
       ▼ (PUBLIC)
sandbox_shared (STATIC: shared.cpp + PUBLIC FILE_SET HEADERS include/sandbox/shared.h + Boost::headers)
       │
       ├──────────────────────────────┐
       ▼ (PUBLIC)                     ▼ (PRIVATE)
sandbox_lib (STATIC: base.cpp    [any standalone tool / secondary target]
  + PUBLIC FILE_SET HEADERS base.h)
       │
       ├──────────────────────────────┐
       ▼ (PRIVATE)                    ▼ (PRIVATE)
sandbox_main (EXECUTABLE)        sandbox_tests (EXECUTABLE + GTest::gtest_main)
```

- **`sandbox_shared`:** Linked by _all_ project targets. Provides `<sandbox/shared.h>`, `Boost::headers`, compiler flags (`sandbox_options`), and the required `boost::throw_exception` implementation so targets that don't depend on `sandbox_lib` still compile and link cleanly with exceptions disabled.
- **`sandbox_lib`:** Compiles core domain logic (`base.cpp`) once so both `sandbox_main` and `sandbox_tests` can link against it without duplicate compilation.

---

## 3. Complete Configuration Files

### `CMakeLists.txt` (Project Root)

```cmake
cmake_minimum_required(VERSION 4.5)
project(sandbox LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ENABLE_SANITIZERS "Enable Address and Undefined Behavior sanitizers" OFF)
option(ENABLE_CLANG_TIDY "Run clang-tidy during build" OFF)
option(GIT_SUBMODULE "Automatically check and initialize git submodules" ON)

# 1. Internal interface target for warnings, sanitizers, and -fno-exceptions
add_library(sandbox_options INTERFACE)

target_compile_definitions(sandbox_options INTERFACE
  BOOST_NO_EXCEPTIONS
)

if(MSVC)
  target_compile_options(sandbox_options INTERFACE /W4 /permissive- /EHs-c-)
  target_compile_definitions(sandbox_options INTERFACE _HAS_EXCEPTIONS=0)
else()
  target_compile_options(sandbox_options INTERFACE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
    -Wnon-virtual-dtor
    -fno-exceptions
  )
endif()

if(ENABLE_SANITIZERS)
  if(MSVC)
    target_compile_options(sandbox_options INTERFACE /fsanitize=address)
  else()
    target_compile_options(sandbox_options INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(sandbox_options INTERFACE -fsanitize=address,undefined)
  endif()
endif()

# 2. External dependencies
find_package(Boost REQUIRED)

# 3. Testing (defines BUILD_TESTING option, default ON)
include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

# 4. Enable clang-tidy after tests/ so GoogleTest is excluded from analysis
if(ENABLE_CLANG_TIDY)
  find_program(CLANG_TIDY_EXE NAMES clang-tidy REQUIRED)
  set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
endif()

add_subdirectory(src)
```

### `src/CMakeLists.txt`

```cmake
# 1. Foundation library linked by ALL project targets
add_library(sandbox_shared STATIC)

target_sources(sandbox_shared
  PRIVATE
    shared.cpp
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS ../include
    FILES
      ../include/sandbox/shared.h
)

target_link_libraries(sandbox_shared
  PUBLIC
    sandbox_options
    Boost::headers
)

# 2. Core domain library (automatically inherits sandbox_shared, options, and Boost)
add_library(sandbox_lib STATIC)

target_sources(sandbox_lib
  PRIVATE
    base.cpp
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS .
    FILES
      base.h
)

target_link_libraries(sandbox_lib PUBLIC sandbox_shared)

# 3. Main executable
add_executable(sandbox_main)

target_sources(sandbox_main
  PRIVATE
    main.cpp
)

target_link_libraries(sandbox_main PRIVATE sandbox_lib)
```

### `src/shared.cpp` (Exception-Free Boost Handler)

When `BOOST_NO_EXCEPTIONS` is defined globally, Boost delegates fatal errors to `boost::throw_exception`. Both overloads must be defined so Boost headers link cleanly.

> **Clang Diagnostic Note:** Do **not** add `[[noreturn]]` on the definitions of `boost::throw_exception` in `shared.cpp`. `<boost/throw_exception.hpp>` declares them without `[[noreturn]]`, and Clang flags `attribute_missing_on_first_decl` if `[[noreturn]]` appears on a redeclaration/definition when omitted on the first declaration. Because `std::abort()` is `[[noreturn]]`, Clang and GCC still infer non-returning behavior automatically.

```cpp
#include <sandbox/shared.h>

#include <boost/throw_exception.hpp>
#include <cstdio>
#include <cstdlib>

namespace boost {

void throw_exception(std::exception const& e) {
    std::fprintf(stderr, "Fatal Boost error (exceptions disabled): %s\n", e.what());
    std::abort();
}

void throw_exception(std::exception const& e, boost::source_location const& loc) {
    std::fprintf(stderr, "Fatal Boost error at %s:%d (%s): %s\n",
                 loc.file_name(), loc.line(), loc.function_name(), e.what());
    std::abort();
}

} // namespace boost
```

### `tests/CMakeLists.txt` (Git Submodule GoogleTest)

Checks whether `external/googletest/CMakeLists.txt` exists (since Git leaves an empty folder for uninitialized submodules) and runs `git submodule update --init --recursive` automatically if needed.

```cmake
set(GTEST_DIR "${PROJECT_SOURCE_DIR}/external/googletest")

if(GIT_SUBMODULE AND NOT EXISTS "${GTEST_DIR}/CMakeLists.txt")
  find_package(Git QUIET)
  if(GIT_FOUND AND EXISTS "${PROJECT_SOURCE_DIR}/.git")
    message(STATUS "Initializing googletest git submodule...")
    execute_process(
      COMMAND "${GIT_EXECUTABLE}" submodule update --init --recursive -- "${GTEST_DIR}"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
      RESULT_VARIABLE GIT_SUBMOD_RESULT
    )
    if(NOT GIT_SUBMOD_RESULT EQUAL 0)
      message(FATAL_ERROR "git submodule update --init failed with exit code ${GIT_SUBMOD_RESULT}. Please checkout submodules manually.")
    endif()
  else()
    message(FATAL_ERROR "googletest submodule not found at ${GTEST_DIR} and Git is unavailable.")
  endif()
endif()

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

add_subdirectory("${GTEST_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/googletest" EXCLUDE_FROM_ALL)

add_executable(sandbox_tests)

target_sources(sandbox_tests
  PRIVATE
    test_base.cpp
)

target_link_libraries(sandbox_tests
  PRIVATE
    sandbox_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(sandbox_tests)
```

### `CMakePresets.json`

`CMakePresets.json` is structured into four top-level sections:

1. **`version`**: Schema version (`8`, supported by CMake 3.28+ and 4.x).
2. **`configurePresets`**: Maps to `cmake --preset <name>`. Uses a `"hidden": true` `base` preset to share Ninja, `binaryDir` (`${sourceDir}/build/${presetName}`), and `CMAKE_EXPORT_COMPILE_COMMANDS=ON` across `debug` and `release`.
3. **`buildPresets`**: Maps to `cmake --build --preset <name>`, linking each build preset to its `configurePreset` binary directory.
4. **`testPresets`**: Maps to `ctest --preset <name>`, configuring parallel test execution (`"jobs": 0`) and failure output (`"outputOnFailure": true`).

```json
{
  "version": 8,
  "configurePresets": [
    {
      "name": "base",
      "hidden": true,
      "generator": "Ninja",
      "binaryDir": "${sourceDir}/build/${presetName}",
      "cacheVariables": {
        "CMAKE_EXPORT_COMPILE_COMMANDS": "ON"
      }
    },
    {
      "name": "debug",
      "displayName": "Debug (Tests + Sanitizers)",
      "inherits": "base",
      "cacheVariables": {
        "CMAKE_BUILD_TYPE": "Debug",
        "BUILD_TESTING": "ON",
        "ENABLE_SANITIZERS": "ON"
      }
    },
    {
      "name": "release",
      "displayName": "Release (Fast, No Tests)",
      "inherits": "base",
      "cacheVariables": {
        "CMAKE_BUILD_TYPE": "Release",
        "BUILD_TESTING": "OFF",
        "ENABLE_SANITIZERS": "OFF"
      }
    }
  ],
  "buildPresets": [
    { "name": "debug", "configurePreset": "debug" },
    { "name": "release", "configurePreset": "release" }
  ],
  "testPresets": [
    {
      "name": "debug",
      "configurePreset": "debug",
      "output": { "outputOnFailure": true },
      "execution": { "jobs": 0 }
    }
  ]
}
```

### `.clang-format`

```yaml
BasedOnStyle: LLVM
Standard: c++23
IndentWidth: 4
ColumnLimit: 100
BreakBeforeBraces: Attach
AllowShortFunctionsOnASingleLine: Inline
SortIncludes: CaseSensitive
IncludeBlocks: Regroup
IncludeCategories:
  - Regex: '^"[^"]+"'
    Priority: 1
  - Regex: "^<sandbox/.*>"
    Priority: 2
  - Regex: "^<.*>"
    Priority: 3
```

### `.clang-tidy`

```yaml
Checks: >
  -*,
  bugprone-*,
  cppcoreguidelines-*,
  modernize-*,
  performance-*,
  readability-*,
  -modernize-use-trailing-return-type,
  -readability-magic-numbers,
  -cppcoreguidelines-avoid-magic-numbers
WarningsAsErrors: ""
HeaderFilterRegex: "^(include|src)/.*"
FormatStyle: file
```

### `.gitignore`

```gitignore
build/
CMakeUserPresets.json
compile_commands.json
.cache/
.DS_Store
```

---

## 4. LazyVim / Neovim Integration

### 1. Enable LazyVim's Built-In C/C++ & CMake Extras

Run `:LazyExtras` in Neovim and enable **`lang.clangd`** and **`lang.cmake`** (or import them in `~/.config/nvim/lua/config/lazy.lua`):

```lua
require("lazy").setup({
  spec = {
    { "LazyVim/LazyVim", import = "lazyvim.plugins" },
    { import = "lazyvim.plugins.extras.lang.clangd" },
    { import = "lazyvim.plugins.extras.lang.cmake" },
    { import = "plugins" },
  },
})
```

- **`lang.clangd`** automatically configures `clangd` with `--clang-tidy`, `--background-index`, `--header-insertion=iwyu`, `clangd_extensions.nvim` (`<leader>ch` to switch header/source), and `clang-format` on save via `conform.nvim`.
- **`lang.cmake`** installs `cmake-tools.nvim`, which automatically detects `CMakePresets.json` (`debug` and `release`).

### 2. Fix Neovim's Default 2-Space C/C++ Indentation

Neovim's built-in `c.vim`/`cpp.vim` filetype plugin forces `shiftwidth = 2`, causing pressing Enter after `{` to indent by 2 spaces until `clang-format` re-indents to 4 spaces on save.

Append this `FileType` autocmd to LazyVim's existing `~/.config/nvim/lua/config/autocmds.lua` (which runs _after_ built-in filetype plugins load, without needing to create an `after/ftplugin/` directory):

```lua
vim.api.nvim_create_autocmd("FileType", {
  pattern = { "c", "cpp" },
  callback = function()
    vim.opt_local.shiftwidth = 4
    vim.opt_local.tabstop = 4
    vim.opt_local.softtabstop = 4
    vim.opt_local.expandtab = true
  end,
})
```

---

## 5. Daily CLI Workflow

```bash
# 1. First-time setup & symlink compile_commands.json for clangd/clang-tidy
git submodule add https://github.com/google/googletest.git external/googletest
cmake --preset debug
ln -sf build/debug/compile_commands.json compile_commands.json

# 2. Build & run unit tests (Debug + ASan/UBSan)
cmake --build --preset debug
ctest --preset debug

# 3. Build optimized Release binary (skips tests & sanitizers)
cmake --preset release
cmake --build --preset release

# 4. Run clang-tidy during compilation when desired
cmake --preset debug -DENABLE_CLANG_TIDY=ON
cmake --build --preset debug
```
