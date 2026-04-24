#include "MaxHeap.h"

//Constructor
MaxHeap::MaxHeap() {
}

//Heap Sorting Functions
void MaxHeap::heapUp(int index) {
    while (index > 0 && heap[parent(index)]->getWorth() < heap[index]->getWorth()) {
        swap(index, parent(index));
        index = parent(index);
    }
}

void MaxHeap::heapDown(int index) {
    int maxIndex = index;
    int left = leftChild(index);
    int right = rightChild(index);

    if (left < heap.size() && heap[left]->getWorth() > heap[maxIndex]->getWorth()) {
        maxIndex = left;
    }

    if (right < heap.size() && heap[right]->getWorth() > heap[maxIndex]->getWorth()) {
        maxIndex = right;
    }

    if (maxIndex != index) {
        swap(index, maxIndex);
        heapDown(maxIndex);
    }
}

//Push
void MaxHeap::push(Item* item) {
    heap.push_back(item);
    heapUp(heap.size() - 1);
}

//Pop
void MaxHeap::pop() {
    if (heap.empty()) return;

    heap[0] = heap.back();
    heap.pop_back();

    if (!heap.empty()) {
        heapDown(0);
    }
}

//Top
Item* MaxHeap::top() {
    if (heap.empty()) return nullptr;
    return heap[0];
}

//Size
int MaxHeap::size() {
    return heap.size();
}

//Empty
bool MaxHeap::empty() {
    return heap.empty();
}

//Get all items
vector<Item*> MaxHeap::getAllItems() {
    return heap;
}

//Destructor
MaxHeap::~MaxHeap() {
   
}