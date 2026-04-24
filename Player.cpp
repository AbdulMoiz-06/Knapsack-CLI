
#include "Player.h"
#include <iostream>

using namespace std;

// Constructor
Player::Player(string playerName, Sack* sack, int maxTries) {
    name = playerName;
    playerSack = sack;
    remainingTries = maxTries;

    swapCount = 0;
    addCount = 0;
    removeCount = 0;
    gemsCollected = 0;
    trapsTaken = 0;
	skipCount = 0;
}

//Getters
string Player::getName() {
    return name;
}

Sack* Player::getSack() {
    return playerSack;
}

int Player::getRemainingTries() {
    return remainingTries;
}

int Player::getSwapCount() {
    return swapCount;
}

int Player::getAddCount() {
    return addCount;
}

int Player::getRemoveCount() {
    return removeCount;
}

int Player::getGemsCollected() {
    return gemsCollected;
}

int Player::getTrapsTaken() {
    return trapsTaken;
}

int Player::getSkipCount() {
    return skipCount;
}

void Player::incrementSkipCount() {
    skipCount++;
}

//Decrement Tries 
void Player::decrementTries() {
    if (remainingTries > 0) {
        remainingTries--;
    }
}

//Increment statistics
void Player::incrementSwapCount() {
    swapCount++;
}

void Player::incrementAddCount() {
    addCount++;
}

void Player::incrementRemoveCount() {
    removeCount++;
}

void Player::incrementGemsCollected() {
    gemsCollected++;
}

void Player::incrementTrapsTaken() {
    trapsTaken++;
}

//Display current status of player
void Player::displayStatus() {
    cout << "\n----------------------------------------" << endl;
    cout << "        PLAYER: " << name << endl;
    cout << "----------------------------------------" << endl;
    cout << "Tries Remaining: " << remainingTries << endl;

    cout << "\nSACK STATUS:" << endl;
    cout << "Capacity: " << playerSack->getCurrentWeight() << "/"
        << playerSack->getCapacity() << " kg ("
        << playerSack->getCapacityPercentage() << "% full)" << endl;
    cout << "Available Space: " << playerSack->getRemainingCapacity() << " kg" << endl;
    cout << "Items in Sack: " << playerSack->getItemCount() << endl;
    cout << "Total Worth: " << playerSack->getTotalWorth() << " points" << endl;
    cout << "Tries Skipped: " << skipCount << endl;

    if (!playerSack->isEmpty()) {
        cout << "\nTOP ITEM (available for swap/remove):" << endl;
        Item* topItem = playerSack->getTop();
        if (topItem != nullptr) {
            topItem->displayItem();
        }
    }

    cout << "----------------------------------------\n" << endl;
}

//Display overall
void Player::displayStatistics() {
    cout << "\n------ STATISTICS FOR " << name << " ------" << endl;
    cout << "Final Total Worth: " << playerSack->getTotalWorth() << " points" << endl;
    cout << "Final Total Weight: " << playerSack->getCurrentWeight() << "/"
        << playerSack->getCapacity() << " kg" << endl;
    cout << "Capacity Utilization: " << playerSack->getCapacityPercentage() << "%" << endl;
    cout << "Items in Sack: " << playerSack->getItemCount() << endl;

    cout << "\nACTIONS PERFORMED:" << endl;
    cout << "  Items Added: " << addCount << endl;
    cout << "  Items Swapped: " << swapCount << endl;
    cout << "  Items Removed: " << removeCount << endl;
    cout << "  Tries Remaining: " << remainingTries << endl;

    cout << "\nSPECIAL ITEMS:" << endl;
    cout << "  Gems Collected: " << gemsCollected << endl;
    cout << "  Traps Taken: " << trapsTaken << endl;

    if (!playerSack->isEmpty()) {
        cout << "\nSACK CONTENTS:" << endl;
        playerSack->displaySack();
    }

    cout << "----------------------------------------\n" << endl;
}

//Destructor
Player::~Player() {
    playerSack = nullptr;
}