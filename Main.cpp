#include <iostream>
#include <ctime>
#include <cstdlib>
#include "KnapsackGame.h"

using namespace std;

int main() {
    srand(time(0));

    Knapsack game;

    game.startGame();

    return 0;
}