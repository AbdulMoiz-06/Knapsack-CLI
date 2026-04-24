#pragma once

#include "Item.h"
#include <vector>

using namespace std;

class MinHeap {
private:
    vector<Item*> heap;  

    int parent(int i) { return (i - 1) / 2; }

    int leftChild(int i) { return 2 * i + 1; }

    int rightChild(int i) { return 2 * i + 2; }

    void swap(int i, int j) {
        Item* temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    void heapUp(int index);

    void heapDown(int index);

public:
    MinHeap();

    void push(Item* item);      
    void pop();                 
    Item* top();                
    int size();                
    bool empty();              
    vector<Item*> getAllItems(); 

    ~MinHeap();
};