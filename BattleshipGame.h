#ifndef BATTLESHIPGAME_H
#define BATTLESHIPGAME_H

#include "Grid.h"
#include "Ship.h"

const int NUM_SHIPS = 5;

class BattleshipGame 
{
private:
    Grid userShipGrid;
    Grid userGuessGrid;
    Grid compShipGrid;
    Grid compGuessGrid;
    Ship fleet[NUM_SHIPS];
    int wins;
    int losses;

    // Pre: None
    // Post: Populates the fleet array with the 5 standard Battleship vessels
    void initFleet();

    // Pre: compShipGrid is initialized and empty
    // Post: Randomly places all 5 ships on the computer's ship grid
    void setupComputerBoard();

    // Pre: userShipGrid is initialized and empty
    // Post: Prompts user to place all 5 ships with valid 1-10 coordinates and directions
    void setupUserBoard();

    // Pre: userGuessGrid and compShipGrid are set up
    // Post: Displays guess grid, prompts user for valid 1-10 coordinates, and records Hit or Miss
    void userFire();

    // Pre: compGuessGrid and userShipGrid are set up
    // Post: Computer fires at an untargeted random cell and displays updated user ship grid
    void computerFire();

public:
    // Pre: None
    // Post: Initializes win/loss counters to 0 and sets up ship definitions
    BattleshipGame();

    // Pre: None
    // Post: Runs complete rounds of Battleship until the user chooses to quit
    void play();
};

#endif;