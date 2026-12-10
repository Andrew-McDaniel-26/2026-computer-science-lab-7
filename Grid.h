#ifndef GRID_H
#define GRID_H

const int BOARD_SIZE = 10;

class Grid 
{
private:
    char board[BOARD_SIZE][BOARD_SIZE];

public:
    // Pre: None
    // Post: Fills the 10x10 grid with water ('~')
    Grid();

    // Pre: None
    // Post: Resets every cell in the grid to '~'
    void reset();

    // Pre: x and y are 0-based array indices (0 to 9)
    // Post: Returns the character stored at coordinate (x, y)
    char getCell(int x, int y) const;

    // Pre: x and y are 0-based array indices (0 to 9), val is '~', '#', 'H', or 'M'
    // Post: Updates coordinate (x, y) with val
    void setCell(int x, int y, char val);

    // Pre: None
    // Post: Displays the 10x10 grid with 1-10 X (horizontal) and Y (vertical) border coordinates
    void display() const;

    // Pre: x and y are 0-based indices, size > 0, dir is 'H' (Horizontal) or 'V" (Vertical)
    // Post: Returns true if the ship fits on the board without overlapping another ship
    bool canPlaceShip(int x, int y, int size, char dir) const;

    // Pre: canPlaceShip(x, y, size, dir) has already returned true
    // Post: Places '#' characters on the grid to represent the ship
    void placeShip(int x, int y, int size, char dir);

    // Pre: None
    // Post: Returns true if no '#' ship segments remain on the grid
    bool isFleetDestroyed() const;
};

#endif
