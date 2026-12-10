// Andrew McDaniel, computer science, 11/8/26
#include <cstdlib>
#include <ctime>
#include "BattleshipGame.h"

int main() 
{
    srand(static_cast<unsigned int>(time(0)));

    BattleshipGame game;
    game.play();

    return 0;
}
