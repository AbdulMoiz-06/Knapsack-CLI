#pragma once

#include "Player.h"
#include <vector>

using namespace std;

class ScoreCard {
private:
    vector<Player*> players;  

    void sortPlayersByWorth();

    void swapPlayers(int i, int j);

public:
    ScoreCard();

    void addPlayer(Player* player);

    void displayLeaderboard();

    void displayWinner();

    Player* getWinner();

    void clearPlayers();

    ~ScoreCard();
};