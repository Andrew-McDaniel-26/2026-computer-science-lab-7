#include "Grid.h"
#include <iostream>

using namespace std;

Grid::Grid() 
{
    reset();
}

void Grid::reset() 
{
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++) 
        {
            board[y][x] = '~';
        }
    }
}

char Grid::getCell(int x, int y) const 
{
    return board[y][x];
}

void Grid::setCell(int x, int y, char val) 
{
    board[y][x] = val;
}

void Grid::display() const 
{
    cout << "    1 2 3 4 5 6 7 8 9 10\n";
    for (int y = 0; y < BOARD_SIZE; y++) 
    {
        // Align single-digit rows (1-9) with row 10
        if (y + 1 < 10) 
        {
            cout << " " << (y + 1) << "  ";
        }
        else 
        {
            cout << (y + 1) << "  ";
        }

        for (int x = 0; x < BOARD_SIZE; x++) 
        {
            cout << board[y][x] << " ";
        }
        cout << "\n";
    }
}

bool Grid::canPlaceShip(int x, int y, int size, char dir) const 
{
    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE)
    {
        return false;
    }

    if (dir == 'H' || dir == 'h') 
    {
        if (x + size > BOARD_SIZE) return false;
        for (int i = 0; i < size; i++) 
        {
            if (board[y][x + i] != '~') return false;
        }
        return true;
    }
    else if (dir == 'V' || dir == 'v')
    {
        if (y + size > BOARD_SIZE) return false;
        for (int i = 0; i < size; i++) 
        {
            if (board[y + i][x] != '~') return false;
        }
        return true;
    }
    return false;
}

void Grid::placeShip(int x, int y, int size, char dir) 
{
    for (int i = 0; i < size; i++) 
    {
        if (dir == 'H' || dir == 'h') 
        {
            board[y][x + i] = '#';
        }
        else 
        {
            board[y + i][x] = '#';
        }
    }
}

bool Grid::isFleetDestroyed() const 
{
    for (int y = 0; y < BOARD_SIZE; y++) 
    {
        for (int x = 0; x < BOARD_SIZE; x++) 
        {
            if (board[y][x] == '#') 
            {
                return false;
            }
        }
    }
    return true;
}
