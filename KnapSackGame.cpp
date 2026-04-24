#include "KnapsackGame.h"
#include <iostream>
#include <limits>

using namespace std;

//Constructor
Knapsack::Knapsack() {
    currentMode = nullptr;
    menuGenerator = new ItemMenuGenerator();
    scoreManager = new ScoreCard();
    numPlayers = 0;
}



//Display Main Menu
void Knapsack::displayMainMenu() {
    cout << "\n---------------------------------------------" << endl;
    cout << "          KNAPSACK STRATEGY GAME" << endl;
    cout << "---------------------------------------------" << endl;
    cout << "  Collect the most valuable items to win!" << endl;
    cout << "---------------------------------------------\n" << endl;
}

//Mode Selction
int Knapsack::getModeSelection() {
    int choice;

    cout << "\n------ SELECT DIFFICULTY MODE ------" << endl;
    cout << "1. Easy Mode   (15 tries, 25kg capacity)" << endl;
    cout << "2. Normal Mode (12 tries, 20kg capacity)" << endl;
    cout << "3. Difficult Mode (10 tries, 15kg capacity)" << endl;
    cout << "----------------------------------------" << endl;
    cout << "Enter choice (1-3): ";

    while (!(cin >> choice) || choice < 1 || choice > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Enter 1, 2, or 3: ";
    }

    return choice;
}

//Plyers Count
int Knapsack::getPlayerCount() {
    int count;

    cout << "\n------ NUMBER OF PLAYERS ------" << endl;
    cout << "Enter number of players (2-8): ";

    while (!(cin >> count) || count < 2 || count > 8) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid! Enter between 2 and 8: ";
    }

    return count;
}

//Create Players
void Knapsack::createPlayers() {
    cout << "\n------ ENTER PLAYER NAMES ------" << endl;

    cin.ignore(); 

    for (int i = 0; i < numPlayers; i++) {
        string name;
        cout << "Player " << (i + 1) << " name: ";
        getline(cin, name);

        Sack* playerSack = currentMode->createSack();

        Player* player = new Player(name, playerSack, currentMode->getMaxTries());

        players.push_back(player);
    }

    cout << "\nAll players registered!" << endl;
}

//Display Menu Items
void Knapsack::displayMenu(vector<Item*>& menu) {
    cout << "\n---------- AVAILABLE ITEMS ----------" << endl;
    for (int i = 0; i < menu.size(); i++) {
        cout << (i + 1) << ". ";
        menu[i]->displayItem();
        cout << endl;
    }
    cout << "----------------------------------------" << endl;
}

//Player Action Selection
int Knapsack::getPlayerAction() {
    int action;

    cout << "\n------ YOUR OPTIONS ------" << endl;
    cout << "1. Add item from menu" << endl;
    cout << "2. Swap top item" << endl;
    cout << "3. Remove top item" << endl;
    cout << "4. Skip this try" << endl;      
    cout << "--------------------------" << endl;
    cout << "Choose action (1-4): ";          // Changed from 1-3 to 1-4

    // Input validation - now accepts 1-4
    while (!(cin >> action) || action < 1 || action > 4) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid! Enter 1, 2, 3, or 4: ";  // Updated message
    }

    return action;
}


//ActionProcessing
void Knapsack::handleAddAction(Player* player, vector<Item*>& menu) {
    int itemChoice;
    cout << "Select item to add (1-5): ";

    while (!(cin >> itemChoice) || itemChoice < 1 || itemChoice > 5) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid! Enter 1-5: ";
    }

    Item* selectedItem = menu[itemChoice - 1];

    if (player->getSack()->addItem(selectedItem)) {
        cout << "\n✓ Successfully added: " << selectedItem->getName() << endl;
        player->incrementAddCount();

        if (selectedItem->isGem()) {
            player->incrementGemsCollected();
            cout << "You collected a GEM!" << endl;
        }
        else if (selectedItem->isTrap()) {
            player->incrementTrapsTaken();
            cout << "WARNING: You took a TRAP!" << endl;
        }

        menu.erase(menu.begin() + (itemChoice - 1));
    }
    else {
        cout << "\nCannot add! Item too heavy for remaining capacity." << endl;
    }
}

//Swap Action Processing
void Knapsack::handleSwapAction(Player* player, vector<Item*>& menu) {
   
    if (player->getSack()->isEmpty()) {
        cout << "\n✗ Sack is empty! Nothing to swap." << endl;
        return;
    }

    int itemChoice;
    cout << "Select item to swap with (1-5): ";

    while (!(cin >> itemChoice) || itemChoice < 1 || itemChoice > 5) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid! Enter 1-5: ";
    }

    Item* selectedItem = menu[itemChoice - 1];
    Item* topItem = player->getSack()->getTop();

    if (player->getSack()->swapTop(selectedItem)) {
        cout << "\n✓ Swapped " << topItem->getName()
            << " with " << selectedItem->getName() << endl;
        player->incrementSwapCount();

        if (selectedItem->isGem()) {
            player->incrementGemsCollected();
            cout << " You got a GEM!" << endl;
        }
        else if (selectedItem->isTrap()) {
            player->incrementTrapsTaken();
            cout << " You got a TRAP!" << endl;
        }

        menu.erase(menu.begin() + (itemChoice - 1));
    }
    else {
        cout << "\n Cannot swap! New item too heavy." << endl;
    }
}

//Remove Action Processing
void Knapsack::handleRemoveAction(Player* player) {
   
    if (player->getSack()->isEmpty()) {
        cout << "\n Sack is empty! Nothing to remove." << endl;
        return;
    }

    Item* removedItem = player->getSack()->removeTop();

    if (removedItem != nullptr) {
        cout << "\n✓ Removed: " << removedItem->getName() << endl;
        player->incrementRemoveCount();
        delete removedItem; 
    }
}

//Skip Action Processing
void Knapsack::handleSkipAction(Player* player) {
    cout << "\nYou chose to skip this try." << endl;
    cout << "No action performed." << endl;
    player->incrementSkipCount();
}

//Play Player Turn
void Knapsack::playPlayerTurn(Player* player) {
    cout << "\n\n----------------------------------------" << endl;
    cout << "    " << player->getName() << "'s TURN" << endl;
    cout << "----------------------------------------" << endl;

    while (player->getRemainingTries() > 0) {
      
        player->displayStatus();

        vector<Item*> menu = menuGenerator->generateMenu();

        displayMenu(menu);

        bool canAdd = false;
        bool canSwap = !player->getSack()->isEmpty();
        bool canRemove = !player->getSack()->isEmpty();

        for (int i = 0; i < menu.size(); i++) {
            if (player->getSack()->getRemainingCapacity() >= menu[i]->getWeight()) {
                canAdd = true;
                break;
            }
        }

        if (!canAdd && !canSwap && !canRemove) {
            cout << "\nYou're stuck! No valid moves available." << endl;
            cout << "Your turn ends here." << endl;
            menuGenerator->clearMenu(menu);
            break;
        }

        int action = getPlayerAction();

        if (action == 1) {
            handleAddAction(player, menu);
        }
        else if (action == 2) {
            handleSwapAction(player, menu);
        }
        else if (action == 3) {
            handleRemoveAction(player);
        }
        else if (action == 4) {              
            handleSkipAction(player);
        }

        player->decrementTries();

        menuGenerator->clearMenu(menu);

        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }

    cout << "\n" << player->getName() << "'s turn complete!" << endl;
    cout << "Final score: " << player->getSack()->getTotalWorth() << " points" << endl;
}

//Start Game function
void Knapsack::startGame() {
    
    displayMainMenu();

    int modeChoice = getModeSelection();

    if (modeChoice == 1) {
        currentMode = new EasyMode();
    }
    else if (modeChoice == 2) {
        currentMode = new NormalMode();
    }
    else {
        currentMode = new DifficultMode();
    }

    currentMode->displayModeInfo();

    numPlayers = getPlayerCount();

    createPlayers();

    cout << "\n\n----------------------------------------" << endl;
    cout << "          GAME STARTING!" << endl;
    cout << "----------------------------------------" << endl;
    cout << "\nPress Enter to begin...";
    cin.get();

    for (int i = 0; i < players.size(); i++) {
        playPlayerTurn(players[i]);
    }

    cout << "\n\n----------------------------------------" << endl;
    cout << "          ALL TURNS COMPLETE!" << endl;
    cout << "          CALCULATING RESULTS..." << endl;
    cout << "----------------------------------------" << endl;

    for (int i = 0; i < players.size(); i++) {
        scoreManager->addPlayer(players[i]);
    }

    scoreManager->displayWinner();

    scoreManager->displayLeaderboard();

    cout << "\nThank you for playing!" << endl;
}

//Destructor
Knapsack::~Knapsack() {

    if (currentMode != nullptr) {
        delete currentMode;
    }

    if (menuGenerator != nullptr) {
        delete menuGenerator;
    }

    if (scoreManager != nullptr) {
        delete scoreManager;
    }
    
    for (int i = 0; i < players.size(); i++) {
        if (players[i]->getSack() != nullptr) {
            delete players[i]->getSack();
        }
        delete players[i];
    }

    players.clear();
}