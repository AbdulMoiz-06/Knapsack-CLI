#include "NormalSack.h"
#include <iostream>

using namespace std;

//Construtor
NormalSack::NormalSack(int cap) : Sack(cap) {
   
}

//add item
bool NormalSack::addItem(Item* item) {
    if (currentWeight + item->getWeight() > capacity) {
        return false;
    }

    itemStack.push(item);
    currentWeight += item->getWeight();

    return true;
}

//Swap top
bool NormalSack::swapTop(Item* newItem) {
    if (itemStack.empty()) {
        return false;
    }

    Item* topItem = itemStack.top();
    int newWeight = currentWeight - topItem->getWeight() + newItem->getWeight();

    if (newWeight > capacity) {
        return false;
    }

    itemStack.pop();
    itemStack.push(newItem);
    currentWeight = newWeight;

    return true;
}

//Remove top
Item* NormalSack::removeTop() {
    if (itemStack.empty()) {
        return nullptr;
    }

    Item* topItem = itemStack.top();
    itemStack.pop();
    currentWeight -= topItem->getWeight();

    return topItem;
}

//Get Top
Item* NormalSack::getTop() {
    return itemStack.top();
}

//Worth Count
int NormalSack::getTotalWorth() {
    if (itemStack.empty()) {
        return 0;
    }

    int count = itemStack.size();
    Item** items = itemStack.getAllItems();

    int totalWorth = 0;
    for (int i = 0; i < count; i++) {
        totalWorth += items[i]->getWorth();
    }

    delete[] items;  // Clean up array
    return totalWorth;
}

//item Count
int NormalSack::getItemCount() {
    return itemStack.size();
}

//Empty Check
bool NormalSack::isEmpty() {
    return itemStack.empty();
}

//Display Sack
void NormalSack::displaySack() {
    if (itemStack.empty()) {
        cout << "Sack is empty." << endl;
        return;
    }

    cout << "\n------ NORMAL SACK CONTENTS ------" << endl;
    cout << "Capacity: " << currentWeight << "/" << capacity << " kg" << endl;
    cout << "Items (most recent at top):" << endl;

    int count = itemStack.size();
    Item** items = itemStack.getAllItems();

    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". ";
        items[i]->displayItem();
        if (i == 0) {
            cout << "   [TOP - Most recent, can swap]" << endl;
        }
        cout << endl;
    }

    delete[] items;
    cout << "----------------------------------------" << endl;
}

//Destructor
NormalSack::~NormalSack() {
    while (!itemStack.empty()) {
        Item* item = itemStack.top();
        itemStack.pop();
        delete item;
    }
}