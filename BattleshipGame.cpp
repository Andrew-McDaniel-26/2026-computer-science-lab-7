#include "BattleshipGame.h"
#include <iostream>
#include <cstdlib>

using namespace std;

BattleshipGame::BattleshipGame() 
{
    wins = 0;
    losses = 0;
    initFleet();
}

void BattleshipGame::initFleet() 
{
    fleet[0] = Ship("Carrier", 5);
    fleet[1] = Ship("Battleship", 4);
    fleet[2] = Ship("Cruiser", 3);
    fleet[3] = Ship("Submarine", 3);
    fleet[4] = Ship("Destroyer", 2);
}

void BattleshipGame::setupComputerBoard() 
{
    for (int i = 0; i < NUM_SHIPS; i++) 
    {
        bool placed = false;
        while (!placed) 
        {
            int x = rand() % BOARD_SIZE;
            int y = rand() % BOARD_SIZE;
            char dir = (rand() % 2 == 0) ? 'H' : 'V';

            if (compShipGrid.canPlaceShip(x, y, fleet[i].size, dir)) 
            {
                compShipGrid.placeShip(x, y, fleet[i].size, dir);
                placed = true;
            }
        }
    }
}

void BattleshipGame::setupUserBoard() 
{
    for (int i = 0; i < NUM_SHIPS; i++) 
    {
        bool placed = false;
        while (!placed) 
        {
            cout << "\n--- Your Current Ship Board ---\n";
            userShipGrid.display();
            cout << "Place your " << fleet[i].name << " (Size: " << fleet[i].size << ")\n";

            int userX, userY;
            char dir;
            cout << "Enter starting X coordinate (1-10): ";
            cin >> userX;
            cout << "Enter starting Y coordinate (1-10): ";
            cin >> userY;
            cout << "Enter direction (H for Horizontal, V for Vertical): ";
            cin >> dir;

            if (cin.fail()) 
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input. Please enter numbers for coordinates.\n";
                continue;
            }

            // Convert 1-10 user input to 0-9 array indices
            int x = userX - 1;
            int y = userY - 1;

            if (userShipGrid.canPlaceShip(x, y, fleet[i].size, dir)) 
            {
                userShipGrid.placeShip(x, y, fleet[i].size, dir);
                placed = true;
            }
            else 
            {
                cout << "Invalid placement! Ship goes off board, overlaps, or direction is invalid. Try again.\n";
            }
        }
    }
}

void BattleshipGame::userFire() 
{
    cout << "\n--- Your Guess Board ---\n";
    userGuessGrid.display();

    int userX, userY;
    int x = -1, y = -1;
    bool validShot = false;

    while (!validShot) 
    {
        cout << "Enter X coordinate to fire at (1-10): ";
        cin >> userX;
        cout << "Enter Y coordinate to fire at (1-10): ";
        cin >> userY;

        if (cin.fail()) 
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Enter numbers 1-10.\n";
            continue;
        }

        x = userX - 1;
        y = userY - 1;

        if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) 
        {
            cout << "Coordinates out of bounds! Choose between 1 and 10.\n";
        }
        else if (userGuessGrid.getCell(x, y) != '~') 
        {
            cout << "You already fired at (" << userX << ", " << userY << ")! Choose a new location.\n";
        }
        else 
        {
            validShot = true;
        }
    }

    if (compShipGrid.getCell(x, y) == '#') 
    {
        cout << "\n>>> You fired at (" << userX << ", " << userY << "): HIT! <<<\n";
        userGuessGrid.setCell(x, y, 'H');
        compShipGrid.setCell(x, y, 'H');
    }
    else 
    {
        cout << "\n>>> You fired at (" << userX << ", " << userY << "): MISS! <<<\n";
        userGuessGrid.setCell(x, y, 'M');
        compShipGrid.setCell(x, y, 'M');
    }
}

void BattleshipGame::computerFire() 
{
    int x, y;
    bool validShot = false;

    while (!validShot) 
    {
        x = rand() % BOARD_SIZE;
        y = rand() % BOARD_SIZE;
        if (compGuessGrid.getCell(x, y) == '~') 
        {
            validShot = true;
        }
    }

    cout << "\n--- Computer's Turn ---\n";
    // Display 1-based coordinates to the user
    cout << "Computer fires at (" << (x + 1) << ", " << (y + 1) << ")... ";

    if (userShipGrid.getCell(x, y) == '#') 
    {
        cout << "HIT!\n";
        compGuessGrid.setCell(x, y, 'H');
        userShipGrid.setCell(x, y, 'H');
    }
    else 
    {
        cout << "MISS!\n";
        compGuessGrid.setCell(x, y, 'M');
        userShipGrid.setCell(x, y, 'M');
    }

    cout << "--- Your Updated Ship Board ---\n";
    userShipGrid.display();
}

void BattleshipGame::play() 
{
    char playAgain = 'Y';

    while (playAgain == 'Y' || playAgain == 'y') 
    {
        userShipGrid.reset();
        userGuessGrid.reset();
        compShipGrid.reset();
        compGuessGrid.reset();

        cout << "====================================\n";
        cout << "       WELCOME TO BATTLESHIP        \n";
        cout << "====================================\n";

        setupComputerBoard();
        setupUserBoard();

        bool gameOver = false;

        while (!gameOver) 
        {
            int choice;
            cout << "\n--- Your Turn ---\n";
            cout << "1. Fire\n";
            cout << "2. View Your Ship Grid\n";
            cout << "3. Surrender\n";
            cout << "Choose an option: ";
            cin >> choice;

            if (cin.fail()) 
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid choice. Enter 1, 2, or 3.\n";
                continue;
            }

            if (choice == 1) 
            {
                userFire();

                if (compShipGrid.isFleetDestroyed()) 
                {
                    cout << "\n******************************************\n";
                    cout << "CONGRATULATIONS! You destroyed the enemy fleet!\n";
                    cout << "******************************************\n";
                    wins++;
                    gameOver = true;
                }
                else 
                {
                    computerFire();
                    if (userShipGrid.isFleetDestroyed()) 
                    {
                        cout << "\n******************************************\n";
                        cout << "GAME OVER! The computer destroyed your fleet!\n";
                        cout << "******************************************\n";
                        losses++;
                        gameOver = true;
                    }
                }
            }
            else if (choice == 2) 
            {
                cout << "\n--- Your Ship Board ---\n";
                userShipGrid.display();
                cout << "\n --- your Guess Board ---\n";
                userGuessGrid.display();
            }
            else if (choice == 3) 
            {
                cout << "\nYou surrendered! Counting as a loss.\n";
                losses++;
                gameOver = true;
            }
            else 
            {
                cout << "Invalid option. Please choose 1, 2, or 3.\n";
            }
        }

        cout << "\nCurrent Record -> Wins: " << wins << " | Losses: " << losses << "\n";
        cout << "Would you like to play again? (Y/N): ";
        cin >> playAgain;
    }

    cout << "Thanks for playing Battleship!\n";
}
