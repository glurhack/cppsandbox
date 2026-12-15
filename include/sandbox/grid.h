#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iterator>
#include <memory>
#include <span>
#define check assert

struct ParticleGridND
{
    using value_type = uint32_t;
    using pointer = value_type *;
    using reference = value_type &;

    struct GridCell
    {

        void AddParticle(value_type ParticleId)
        {
            m_ParticlesSpan[m_Size++] = ParticleId;
        }
        bool RemoveParticle(value_type ParticleId)
        {
            if (m_Size == 0)
                return false;

            auto spn = m_ParticlesSpan.subspan(0, m_Size);
            auto NewEnd = std::ranges::remove(spn, ParticleId).begin();
            if (NewEnd < std::end(spn))
            {
                m_Size = NewEnd - std::begin(spn);
                return true;
            }
            return false;
        }
        std::span<value_type> m_ParticlesSpan{};
        size_t m_Size{0};
    };

    struct NeighborsIterator
    {

        NeighborsIterator(ParticleGridND *ParticleGridPtr, size_t const Row, size_t const Col) : m_ParticleGridPtr{ParticleGridPtr}, m_Row{Row}, m_Col{Col}
        {
            auto_seek();
        }

        auto &operator++()
        {
            ++m_InCellIndex;
            auto_seek();

            return *this;
        }
        void auto_seek()
        {
            while (m_OffsetIndex < 9)
            {
                const auto &[RowOffset, ColOffset] = Offsets[m_OffsetIndex];
                int32_t const NeighborRow = static_cast<int32_t>(m_Row) + RowOffset;
                int32_t const NeighborCol = static_cast<int32_t>(m_Col) + ColOffset;
                if (NeighborRow >= 0 && NeighborRow < m_ParticleGridPtr->m_Rows && NeighborCol >= 0 && NeighborCol < m_ParticleGridPtr->m_Cols)
                {
                    m_NeighborRow = NeighborRow;
                    m_NeighborCol = NeighborCol;

                    if (m_InCellIndex < m_ParticleGridPtr->GetGridCell(m_NeighborRow, m_NeighborCol).m_Size)
                        return;
                    m_InCellIndex = 0;
                }
                ++m_OffsetIndex;
            }
        }
        bool operator==(std::default_sentinel_t) const { return m_OffsetIndex >= 9; }
        reference operator*() const
        {
            return m_ParticleGridPtr->GetGridCell(m_NeighborRow, m_NeighborCol).m_ParticlesSpan[m_InCellIndex];
        }

        static constexpr int32_t Offsets[9][2] = {
            {-1, -1},
            {-1, 0},
            {-1, 1},
            {0, -1},
            {0, 0},
            {0, 1},
            {1, -1},
            {1, 0},
            {1, 1},
        };

        ParticleGridND *m_ParticleGridPtr{nullptr};
        size_t const m_Row{0};
        size_t const m_Col{0};
        size_t m_NeighborRow{0};
        size_t m_NeighborCol{0};
        size_t m_OffsetIndex{0};
        size_t m_InCellIndex{0};
    };

    struct CellNeighborsIterable
    {
        auto begin() const
        {
            return NeighborsIterator{m_ParticleGrid, m_Row, m_Col};
        }
        static std::default_sentinel_t end()
        {
            return {};
        }
        ParticleGridND *m_ParticleGrid{nullptr};
        size_t const m_Row{0};
        size_t const m_Col{0};
    };

    struct GridCellWrap
    {
        auto GetCellIterable() const
        {
            GridCell &Cell = m_ParticleGrid->GetGridCell(m_Row, m_Col);
            return Cell.m_ParticlesSpan.subspan(0, Cell.m_Size);
        }
        auto GetCellNeighborIterable() const
        {
            return CellNeighborsIterable{m_ParticleGrid, m_Row, m_Col};
        }
        ParticleGridND *m_ParticleGrid{nullptr};
        size_t const m_Row{0};
        size_t const m_Col{0};
    };

    ParticleGridND(size_t Rows, size_t Cols, size_t CellCapacity, float Width, float Height) : m_Rows{Rows}, m_Cols{Cols}, m_CellCapacity{CellCapacity}, m_Width{Width}, m_Height{Height}
    {
        check(m_Width > 0 && m_Height > 0);
        Grid = std::make_unique<GridCell[]>(m_Rows * m_Cols);
        ParticlesGlobal = std::make_unique<value_type[]>(m_Rows * m_Cols * m_CellCapacity);
        for (size_t i = 0; i < m_Rows; ++i)
            for (size_t j = 0; j < m_Cols; ++j)
                GetGridCell(i, j).m_ParticlesSpan = std::span<value_type>{ParticlesGlobal.get() + i * m_Cols + j, m_CellCapacity};
    }

    bool AddParticle(float X, float Y, value_type ParticleId)
    {
        check(X < m_Width && Y < m_Height);
        const auto &[Row, Column] = CoordsToGrid(X, Y);
        auto &GridCell = GetGridCell(Row, Column);
        if (GridCell.m_Size < m_CellCapacity)
        {
            GridCell.AddParticle(ParticleId);
            return true;
        }
        return false;
    }
    bool RemoveParticle(float X, float Y, value_type ParticleId)
    {
        check(X < m_Width && Y < m_Height);
        const auto &[Row, Column] = CoordsToGrid(X, Y);
        return GetGridCell(Row, Column).RemoveParticle(ParticleId);
    }

    std::pair<size_t, size_t> CoordsToGrid(float X, float Y) const
    {
        check(X >= 0 && X < m_Width && Y >= 0 && Y < m_Height);
        size_t Row = std::floor(Y / m_Height * m_Rows);
        size_t Column = std::floor(X / m_Width * m_Cols);
        check(Row < m_Rows && Column < m_Cols);

        return std::make_pair(Row, Column);
    }

    GridCellWrap GetSmartGridCellFromCoords(float const X, float const Y)
    {
        auto const &[Row, Col] = CoordsToGrid(X, Y);
        return GetSmartGridCell(Row, Col);
    }
    GridCellWrap GetSmartGridCell(size_t const Row, size_t const Col)
    {
        return GridCellWrap{this, Row, Col};
    }

  protected:
    GridCell &GetGridCell(size_t const Row, size_t const Col)
    {
        return *(Grid.get() + Row * m_Cols + Col);
    }
    std::unique_ptr<GridCell[]> Grid{nullptr};
    std::unique_ptr<value_type[]> ParticlesGlobal{nullptr};
    size_t m_Rows{0};
    size_t m_Cols{0};
    size_t m_CellCapacity{0};
    float m_Width{1.f};
    float m_Height{1.f};
};
