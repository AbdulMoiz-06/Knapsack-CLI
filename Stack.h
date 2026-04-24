#pragma once

#include "Item.h"

class StackNode {
public:
    Item* data;
    StackNode* next;

    StackNode(Item* item) {
        data = item;
        next = nullptr;
    }
};

class Stack {
private:
    StackNode* topNode;
    int count;

public:
    Stack();

    void push(Item* item);
    void pop();
    Item* top();
    int size();
    bool empty();
    Item** getAllItems();

    ~Stack();
};