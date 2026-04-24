#include "DifficultMode.h"

//Constructor 
DifficultMode::DifficultMode() {
    maxTries = 10;       
    SackCapacity = 15;  
}

//Get Max Tries
int DifficultMode::getMaxTries() {
    return maxTries;  
}

//Get Sack capacity
int DifficultMode::getSackCapacity() {
    return SackCapacity;  
}

//Create Sack
Sack* DifficultMode::createSack() {
    return new DifficultSack(SackCapacity);  
}

// Mode name
string DifficultMode::getModeName() {
    return "Difficult";
}
//Destructor
DifficultMode::~DifficultMode() {
    
}