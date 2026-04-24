#include "MinHeap.h"

//Constructor
MinHeap::MinHeap() {
    
}

//Heap Sorting Functions
void MinHeap::heapUp(int index) {
    while (index > 0 && heap[parent(index)]->getWorth() > heap[index]->getWorth()) {
        swap(index, parent(index));
        index = parent(index);
    }
}

void MinHeap::heapDown(int index) {
    int minIndex = index;
    int left = leftChild(index);
    int right = rightChild(index);

    if (left < heap.size() && heap[left]->getWorth() < heap[minIndex]->getWorth()) {
        minIndex = left;
    }

    if (right < heap.size() && heap[right]->getWorth() < heap[minIndex]->getWorth()) {
        minIndex = right;
    }

    if (minIndex != index) {
        swap(index, minIndex);
        heapDown(minIndex);
    }
}

//Push
void MinHeap::push(Item* item) {
    heap.push_back(item);          
    heapUp(heap.size() - 1);    
}

//Pop
void MinHeap::pop() {
    if (heap.empty()) return;

    heap[0] = heap.back();   
    heap.pop_back();         

    if (!heap.empty()) {
        heapDown(0);      
    }
}

//Top
Item* MinHeap::top() {
    if (heap.empty()) return nullptr;
    return heap[0];
}

//Size
int MinHeap::size() {
    return heap.size();
}

//Empty Check
bool MinHeap::empty() {
    return heap.empty();
}

//Get All Items
vector<Item*> MinHeap::getAllItems() {
    return heap;
}

//Destructor
MinHeap::~MinHeap() {
    
}