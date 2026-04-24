#include "Stack.h"

//Constructor
Stack::Stack() {
    topNode = nullptr;
    count = 0;
}

//Push
void Stack::push(Item* item) {
    StackNode* newNode = new StackNode(item);
    newNode->next = topNode;
    topNode = newNode;
    count++;
}

//Pop
void Stack::pop() {
    if (topNode == nullptr) return;

    StackNode* temp = topNode;
    topNode = topNode->next;
    delete temp;
    count--;
}

//Top
Item* Stack::top() {
    if (topNode == nullptr) return nullptr;
    return topNode->data;
}

//Size
int Stack::size() {
    return count;
}

// Empty
bool Stack::empty() {
    return topNode == nullptr;
}

// Get All Items
Item** Stack::getAllItems() {
    if (count == 0) return nullptr;

    Item** items = new Item * [count];
    StackNode* current = topNode;
    int index = 0;

    while (current != nullptr) {
        items[index++] = current->data;
        current = current->next;
    }

    return items;
}

//Destructor
Stack::~Stack() {
    while (topNode != nullptr) {
        StackNode* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
}