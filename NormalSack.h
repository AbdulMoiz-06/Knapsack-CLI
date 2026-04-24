#pragma once

#include "Sack.h"
#include "Stack.h"  

class NormalSack : public Sack {
private:
    Stack itemStack;  

public:
    NormalSack(int cap);

    bool addItem(Item* item) override;
    bool swapTop(Item* newItem) override;
    Item* removeTop() override;
    Item* getTop() override;
    int getTotalWorth() override;
    int getItemCount() override;
    bool isEmpty() override;
    void displaySack() override;

    ~NormalSack();
};