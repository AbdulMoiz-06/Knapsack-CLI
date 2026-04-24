#pragma once

#include <string>
#include "Sack.h"

using namespace std;

class Player {
private:
    string name;             
    Sack* playerSack;         
    int remainingTries;      
    int swapCount;           
    int addCount;             
    int removeCount;          
    int gemsCollected;        
    int trapsTaken;   
    int skipCount;

public:
    Player(string playerName, Sack* sack, int maxTries);

    string getName();
    Sack* getSack();
    int getRemainingTries();
    int getSwapCount();
    int getAddCount();
    int getRemoveCount();
    int getGemsCollected();
    int getTrapsTaken();

    void decrementTries();

    void incrementSwapCount();
    void incrementAddCount();
    void incrementRemoveCount();
    void incrementGemsCollected();
    void incrementTrapsTaken();
    int getSkipCount();      
    void incrementSkipCount();

    void displayStatus();

    void displayStatistics();

    ~Player();
};