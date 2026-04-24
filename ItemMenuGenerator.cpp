#include "ItemMenuGenerator.h"
#include <iostream>
#include <cstdlib>

using namespace std;

//Pairs for Item Generation Randomly
ItemMenuGenerator::ItemMenuGenerator() {
    itemPairs.push_back({ "Common", "Rare" });
    itemPairs.push_back({ "Rare", "Epic" });
    itemPairs.push_back({ "Epic", "Legendary" });
}

vector<Item*> ItemMenuGenerator::generateMenu() {
    vector<Item*> menu;

    // Random Pair Selection
    int pairIndex = rand() % 3;  
    vector<string> selectedPair = itemPairs[pairIndex];

    // Random Item Generation From pair
    for (int i = 0; i < 5; i++) {
        int typeIndex = rand() % 2;
        string itemType = selectedPair[typeIndex];

        Item* newItem = new Item(itemType);
        menu.push_back(newItem);
    }

    //Random Gem/Trap Addition
    GemTrap(menu);

    return menu;
}

//Random Gem/Trap Item at random index
void ItemMenuGenerator::GemTrap(vector<Item*>& menu) {
    
    int choice = rand() % 4;  

	//No Gem/Trap Addition
    if (choice == 0) {
        return;
    }

    //Gem Only
    if (choice == 1) {
        int replaceIndex = rand() % 5;  
        delete menu[replaceIndex];      
        menu[replaceIndex] = new Item("Gem");  
    }

	//Trap Only
    else if (choice == 2) {
        int replaceIndex = rand() % 5;
        delete menu[replaceIndex];
        menu[replaceIndex] = new Item("Trap");  
    }

	//Both Gem and Trap
    else if (choice == 3) {
        int gemIndex = rand() % 5;
        delete menu[gemIndex];
        menu[gemIndex] = new Item("Gem");

        int trapIndex;
        do {
            trapIndex = rand() % 5;
        } while (trapIndex == gemIndex);  

        delete menu[trapIndex];
        menu[trapIndex] = new Item("Trap");
    }
}

//Display Item Menu
void ItemMenuGenerator::displayMenu(vector<Item*>& menu) {
    cout << "\nItem Menu" << endl;

    for (int i = 0; i < menu.size(); i++) {
        cout << (i + 1) << ". ";  
        menu[i]->displayItem();
        cout << endl;
    }

    cout << endl;
}

//Clear Item Menu
void ItemMenuGenerator::clearMenu(vector<Item*>& menu) {
    for (int i = 0; i < menu.size(); i++) {
        delete menu[i]; 
    }
    menu.clear();  
}

//Destructor
ItemMenuGenerator::~ItemMenuGenerator() {

}