#include "ScoreCard.h"
#include <iostream>

using namespace std;

//Constructor
ScoreCard::ScoreCard() {
    // Vector starts empty
}

//Add Player
void ScoreCard::addPlayer(Player* player) {
    players.push_back(player);
}

//Swap for sorting
void ScoreCard::swapPlayers(int i, int j) {
    Player* temp = players[i];
    players[i] = players[j];
    players[j] = temp;
}

//Selection Sort Players by Worth
void ScoreCard::sortPlayersByWorth() {
    int n = players.size();

    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;

        for (int j = i + 1; j < n; j++) {
            int worthJ = players[j]->getSack()->getTotalWorth();
            int worthMax = players[maxIndex]->getSack()->getTotalWorth();

            if (worthJ > worthMax) {
                maxIndex = j;
            }
            else if (worthJ == worthMax) {
                int utilizationJ = players[j]->getSack()->getCapacityPercentage();
                int utilizationMax = players[maxIndex]->getSack()->getCapacityPercentage();

                if (utilizationJ > utilizationMax) {
                    maxIndex = j;
                }
                else if (utilizationJ == utilizationMax) {
                    int itemsJ = players[j]->getSack()->getItemCount();
                    int itemsMax = players[maxIndex]->getSack()->getItemCount();

                    if (itemsJ > itemsMax) {
                        maxIndex = j;
                    }
                }
            }
        }

        if (maxIndex != i) {
            swapPlayers(i, maxIndex);
        }
    }
}

//Display Leaderboard
void ScoreCard::displayLeaderboard() {
    if (players.empty()) {
        cout << "No players to display." << endl;
        return;
    }

    sortPlayersByWorth();

    cout << "\n----------------------------------------" << endl;
    cout << "          FINAL LEADERBOARD" << endl;
    cout << "----------------------------------------\n" << endl;

    for (int i = 0; i < players.size(); i++) {
        Player* player = players[i];

        cout << "RANK " << (i + 1);
        if (i == 0) cout << " [WINNER]";
        else if (i == 1) cout << " 2nd";
        else if (i == 2) cout << " 3rd";
        cout << ": " << player->getName() << endl;

        cout << "----------------------------------------" << endl;

        cout << " Total Worth: " << player->getSack()->getTotalWorth() << " points" << endl;
        cout << " Total Weight: " << player->getSack()->getCurrentWeight() << "/"
            << player->getSack()->getCapacity() << " kg" << endl;
        cout << " Capacity Used: " << player->getSack()->getCapacityPercentage() << "%" << endl;
        cout << " Items in Sack: " << player->getSack()->getItemCount() << endl;

        cout << "\nActions Performed:" << endl;
        cout << "   Items Added: " << player->getAddCount() << endl;
        cout << "   Swaps Used: " << player->getSwapCount() << endl;
        cout << "   Items Removed: " << player->getRemoveCount() << endl;
        cout << "   Tries Remaining: " << player->getRemainingTries() << endl;

        cout << "\nSpecial Items:" << endl;
        cout << "   Gems Collected: " << player->getGemsCollected() << endl;
        cout << "   Traps Taken: " << player->getTrapsTaken() << endl;

        cout << "----------------------------------------\n" << endl;
    }

    cout << "----------------------------------------\n" << endl;
}

//Display Winner
void ScoreCard::displayWinner() {
    if (players.empty()) {
        cout << "No players available." << endl;
        return;
    }

    sortPlayersByWorth();

    Player* winner = players[0];

    cout << "\n----------------------------------------" << endl;
    cout << "           GAME OVER " << endl;
    cout << "----------------------------------------\n" << endl;

    cout << " WINNER: " << winner->getName() << " 1st\n" << endl;

    cout << "Final Score: " << winner->getSack()->getTotalWorth() << " points" << endl;
    cout << "Items Collected: " << winner->getSack()->getItemCount() << endl;
    cout << "Capacity Used: " << winner->getSack()->getCapacityPercentage() << "%" << endl;

    cout << "\n----------------------------------------\n" << endl;
}

//Get Winner
Player* ScoreCard::getWinner() {
    if (players.empty()) {
        return nullptr;
    }

    sortPlayersByWorth();
    return players[0];
}

// Clear Players
void ScoreCard::clearPlayers() {
    players.clear();
}

//Destructor
ScoreCard::~ScoreCard() {
    players.clear();
}