#include "Sack.h"
#include <iostream>

using namespace std;

//Constructor
Sack::Sack(int cap) {
    capacity = cap;         
    currentWeight = 0;      
}

//Get remaining capacity
int Sack::getRemainingCapacity() {
    return capacity - currentWeight;
}

//Get current weight
int Sack::getCurrentWeight() {
    return currentWeight;
}

//Get capacity
int Sack::getCapacity() {
    return capacity;
}

//Get capacity percentage
int Sack::getCapacityPercentage() {
    if (capacity == 0) return 0;  
    return (currentWeight * 100) / capacity;
}

//Destructor
Sack::~Sack() {

}