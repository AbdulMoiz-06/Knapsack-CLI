#pragma once

#include "GameMode.h"
#include "EasyMode.h"
#include "NormalMode.h"
#include "DifficultMode.h"
#include "Player.h"
#include "ItemMenuGenerator.h"
#include "ScoreCard.h"
#include <vector>

using namespace std;

class Knapsack {
private:
    GameMode* currentMode;              
    vector<Player*> players;           
    ItemMenuGenerator* menuGenerator;  
    ScoreCard* scoreManager;            
    int numPlayers;                     

    void displayMainMenu();             
    int getModeSelection();            
    int getPlayerCount();              
    void createPlayers();             
    void playPlayerTurn(Player* player); 
    void displayMenu(vector<Item*>& menu); 
    int getPlayerAction();             
    void handleAddAction(Player* player, vector<Item*>& menu); 
    void handleSwapAction(Player* player, vector<Item*>& menu); 
    void handleRemoveAction(Player* player); 
    void handleSkipAction(Player* player);
    //void clearScreen();             

public:
    Knapsack();

    void startGame();

    ~Knapsack();
};