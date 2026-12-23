#include <iostream>
#include <cassert>
#include "../src/board.hpp"

template <std::size_t N>
void uniqueGrid(char (&grid)[N][N])
{
    for (std::size_t i = 0; i < N; ++i)
        for (std::size_t j = 0; j < N; ++j)
            grid[i][j] = static_cast<char>(i*N + j + 33);
}

int main()
{
    char grid[5][5];
    uniqueGrid(grid);
    assert(scanMatches(grid).points == 0);
    grid[4][2] = grid[4][3] = grid[4][4] = 'x';
    auto h = scanMatches(grid);
    assert(h.points == 10 && h.marked[4][2] && h.marked[4][4]);
    uniqueGrid(grid);
    grid[2][4] = grid[3][4] = grid[4][4] = 'x';
    assert(scanMatches(grid).points == 10);
    uniqueGrid(grid);
    grid[2][0] = grid[3][1] = grid[4][2] = 'x';
    assert(scanMatches(grid).points == 20);
    uniqueGrid(grid);
    grid[2][4] = grid[3][3] = grid[4][2] = 'x';
    assert(scanMatches(grid).points == 20);
    uniqueGrid(grid);
    grid[0][0] = grid[0][1] = grid[0][2] = grid[0][3] = 'x';
    assert(scanMatches(grid).points == 20); // overlapping windows
    uniqueGrid(grid);
    grid[4][4] = grid[3][4] = grid[2][4] = grid[4][3] = grid[4][2] = 'x';
    auto l = scanMatches(grid);
    assert(l.points == 45); // two linear matches plus one L bonus
    for (const auto& row : grid) (void)row;
    assert(l.marked[4][4] && l.marked[2][4] && l.marked[4][2]);
    char empty[5][5];
    for (auto& row : empty) for (auto& c : row) c = ' ';
    assert(scanMatches(empty).points == 0);
    char gravity[4][4] = {{'a',' ',' ','z'},{' ','x',' ','y'},
                           {'b',' ',' ','x'},{' ','y',' ','w'}};
    applyGravity(gravity);
    assert(gravity[0][0]==' ' && gravity[1][0]==' ' &&
           gravity[2][0]=='a' && gravity[3][0]=='b');
    assert(gravity[2][1]=='x' && gravity[3][1]=='y');
    assert(gravity[0][3]=='z' && gravity[3][3]=='w');
    for (int r=0; r<4; ++r) assert(gravity[r][2]==' ');
    assert(validSwap(8,1,1,1,2) && validSwap(8,8,8,7,8));
    assert(validSwap(10,10,10,10,9));
    assert(!validSwap(8,1,1,2,2) && !validSwap(8,1,1,1,1));
    assert(!validSwap(8,0,1,1,1) && !validSwap(8,8,8,9,8));
    assert(!validSwap(10,-99,1,1,1) && !validSwap(10,1,1,1,99));
    std::cout << "Board tests passed.\n";
}
