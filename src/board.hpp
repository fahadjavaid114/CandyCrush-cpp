#pragma once

#include <cstddef>
#include <initializer_list>

template <std::size_t N>
struct MatchResult {
    int points = 0;
    bool marked[N][N] = {};
};

// Count overlapping patterns and mark every participating cell. Empty cells
// never match. A diagonal is counted once for each distinct three-cell segment.
template <std::size_t N>
MatchResult<N> scanMatches(const char (&grid)[N][N])
{
    MatchResult<N> result;
    const int n = static_cast<int>(N);
    const int directions[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) {
            if (grid[r][c] == ' ') continue;
            for (const auto& d : directions) {
                const int er = r + 2 * d[0], ec = c + 2 * d[1];
                if (er < 0 || er >= n || ec < 0 || ec >= n) continue;
                if (grid[r][c] == grid[r+d[0]][c+d[1]] &&
                    grid[r][c] == grid[er][ec]) {
                    result.points += (d[0] != 0 && d[1] != 0) ? 20 : 10;
                    for (int k = 0; k < 3; ++k)
                        result.marked[r+k*d[0]][c+k*d[1]] = true;
                }
            }
            // Each corner may form a five-cell L in any of four orientations.
            for (int dr : {-1, 1})
                for (int dc : {-1, 1}) {
                    const int er = r + 2*dr, ec = c + 2*dc;
                    if (er < 0 || er >= n || ec < 0 || ec >= n) continue;
                    const char candy = grid[r][c];
                    if (grid[r+dr][c] == candy && grid[er][c] == candy &&
                        grid[r][c+dc] == candy && grid[r][ec] == candy) {
                        result.points += 25;
                        result.marked[r][c] = true;
                        for (int k = 1; k < 3; ++k) {
                            result.marked[r+k*dr][c] = true;
                            result.marked[r][c+k*dc] = true;
                        }
                    }
                }
        }
    return result;
}

// Compact each column without ever accessing beyond the last row.
template <std::size_t N>
void applyGravity(char (&grid)[N][N])
{
    for (std::size_t c = 0; c < N; ++c) {
        int destination = static_cast<int>(N) - 1;
        for (int r = destination; r >= 0; --r)
            if (grid[r][c] != ' ') grid[destination--][c] = grid[r][c];
        while (destination >= 0) grid[destination--][c] = ' ';
    }
}

// Coordinates are one-based, as displayed to the player.
inline bool validSwap(int size, int r1, int c1, int r2, int c2)
{
    if (r1 < 1 || r1 > size || r2 < 1 || r2 > size ||
        c1 < 1 || c1 > size || c2 < 1 || c2 > size) return false;
    const int dr = (r1 > r2 ? r1-r2 : r2-r1);
    const int dc = (c1 > c2 ? c1-c2 : c2-c1);
    return dr + dc == 1;
}
