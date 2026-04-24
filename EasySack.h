#pragma once

#include "Sack.h"
#include "MinHeap.h"  

class EasySack : public Sack {
private:
    MinHeap minHeap;  

public:
    EasySack(int cap);

    bool addItem(Item* item) override;
    bool swapTop(Item* newItem) override;
    Item* removeTop() override;
    Item* getTop() override;
    int getTotalWorth() override;
    int getItemCount() override;
    bool isEmpty() override;
    void displaySack() override;

    ~EasySack();
};