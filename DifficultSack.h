#pragma once

#include "Sack.h"
#include "MaxHeap.h"  

class DifficultSack : public Sack {
private:
    MaxHeap maxHeap; 

public:
    DifficultSack(int cap);

    bool addItem(Item* item) override;
    bool swapTop(Item* newItem) override;
    Item* removeTop() override;
    Item* getTop() override;
    int getTotalWorth() override;
    int getItemCount() override;
    bool isEmpty() override;
    void displaySack() override;

    ~DifficultSack();
};