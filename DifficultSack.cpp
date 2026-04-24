#include "DifficultSack.h"
#include <iostream>

using namespace std;

//Constructor
DifficultSack::DifficultSack(int cap) : Sack(cap) {
    
}

//Add item
bool DifficultSack::addItem(Item* item) {
    if (currentWeight + item->getWeight() > capacity) {
        return false;
    }

    maxHeap.push(item);
    currentWeight += item->getWeight();

    return true;
}

//Swap top
bool DifficultSack::swapTop(Item* newItem) {
    if (maxHeap.empty()) {
        return false;
    }

    Item* topItem = maxHeap.top();
    int newWeight = currentWeight - topItem->getWeight() + newItem->getWeight();

    if (newWeight > capacity) {
        return false;
    }

    maxHeap.pop();
    maxHeap.push(newItem);
    currentWeight = newWeight;

    return true;
}

//Remove top
Item* DifficultSack::removeTop() {
    if (maxHeap.empty()) {
        return nullptr;
    }

    Item* topItem = maxHeap.top();
    maxHeap.pop();
    currentWeight -= topItem->getWeight();

    return topItem;
}

//Get top
Item* DifficultSack::getTop() {
    return maxHeap.top();
}

//Get total worth
int DifficultSack::getTotalWorth() {
    if (maxHeap.empty()) {
        return 0;
    }

    vector<Item*> items = maxHeap.getAllItems();
    int totalWorth = 0;

    for (int i = 0; i < items.size(); i++) {
        totalWorth += items[i]->getWorth();
    }

    return totalWorth;
}

//Get Item Count
int DifficultSack::getItemCount() {
    return maxHeap.size();
}

//Empty Check
bool DifficultSack::isEmpty() {
    return maxHeap.empty();
}

//Display Sack
void DifficultSack::displaySack() {
    if (maxHeap.empty()) {
        cout << "Sack is empty." << endl;
        return;
    }

    cout << "\n------ DIFFICULT SACK CONTENTS ------" << endl;
    cout << "Capacity: " << currentWeight << "/" << capacity << " kg" << endl;
    cout << "Items (highest worth at top):" << endl;

    vector<Item*> items = maxHeap.getAllItems();

    // Sort by worth descending (max at top)
    for (int i = 0; i < items.size() - 1; i++) {
        for (int j = 0; j < items.size() - i - 1; j++) {
            if (items[j]->getWorth() < items[j + 1]->getWorth()) {
                Item* temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < items.size(); i++) {
        cout << (i + 1) << ". ";
        items[i]->displayItem();
        if (i == 0) {
            cout << "   [TOP - Your BEST item, only this can be swapped!]" << endl;
        }
        cout << endl;
    }

    cout << "----------------------------------------" << endl;
}

//Destructor
DifficultSack::~DifficultSack() {
    while (!maxHeap.empty()) {
        Item* item = maxHeap.top();
        maxHeap.pop();
        delete item;
    }
}