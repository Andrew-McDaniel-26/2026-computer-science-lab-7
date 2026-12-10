#ifndef SHIP_H
#define SHIP_H

#include <string>

using namespace std;

class Ship 
{
public:
    string name;
    int size;

    // Pre: None
    // Post: makes a default empty ship
    Ship();

    // Pre: n is a valid string, s > 0
    // Post: makes ship with a name and size
    Ship(string n, int s);
};

#endif
