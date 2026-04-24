#include "EasySack.h"
#include <iostream>

using namespace std;

//Constructor
EasySack::EasySack(int cap) : Sack(cap) {
    
}

// Add item
bool EasySack::addItem(Item* item) {
    if (currentWeight + item->getWeight() > capacity) {
        return false;
    }

    minHeap.push(item);
    currentWeight += item->getWeight();

    return true;
}

//Swap Top
bool EasySack::swapTop(Item* newItem) {
    if (minHeap.empty()) {
        return false;
    }

    Item* topItem = minHeap.top();
    int newWeight = currentWeight - topItem->getWeight() + newItem->getWeight();

    if (newWeight > capacity) {
        return false;
    }

    minHeap.pop();
    minHeap.push(newItem);
    currentWeight = newWeight;

    return true;
}

//Remove Top
Item* EasySack::removeTop() {
    if (minHeap.empty()) {
        return nullptr;
    }

    Item* topItem = minHeap.top();
    minHeap.pop();
    currentWeight -= topItem->getWeight();

    return topItem;
}

//Get Top
Item* EasySack::getTop() {
    return minHeap.top();
}

//total Worth
int EasySack::getTotalWorth() {
    if (minHeap.empty()) {
        return 0;
    }

    vector<Item*> items = minHeap.getAllItems();
    int totalWorth = 0;

    for (int i = 0; i < items.size(); i++) {
        totalWorth += items[i]->getWorth();
    }

    return totalWorth;
}

//Item Count
int EasySack::getItemCount() {
    return minHeap.size();
}
//Empty Check
bool EasySack::isEmpty() {
    return minHeap.empty();
}

//Display Sack
void EasySack::displaySack() {
    if (minHeap.empty()) {
        cout << "Sack is empty." << endl;
        return;
    }

    cout << "\n------ EASY SACK CONTENTS ------" << endl;
    cout << "Capacity: " << currentWeight << "/" << capacity << " kg" << endl;
    cout << "Items (lowest worth at top):" << endl;

    vector<Item*> items = minHeap.getAllItems();

    // Sort by worth to display properly (min at top)
    for (int i = 0; i < items.size() - 1; i++) {
        for (int j = 0; j < items.size() - i - 1; j++) {
            if (items[j]->getWorth() > items[j + 1]->getWorth()) {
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
            cout << "   [TOP - Can swap this]" << endl;
        }
        cout << endl;
    }

    cout << "----------------------------------------" << endl;
}

//Destructor 
EasySack::~EasySack() {
    while (!minHeap.empty()) {
        Item* item = minHeap.top();
        minHeap.pop();
        delete item;
    }
}