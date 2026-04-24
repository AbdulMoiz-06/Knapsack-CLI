#include "NormalMode.h"

//Constructor
NormalMode::NormalMode() {
    maxTries = 12;      
    SackCapacity = 20;   
}

//get Tries
int NormalMode::getMaxTries() {
    return maxTries;  
}

//Get Capacity
int NormalMode::getSackCapacity() {
    return SackCapacity;  
}

// Create Sack
Sack* NormalMode::createSack() {
    return new NormalSack(SackCapacity);  
}

//Mode name
string NormalMode::getModeName() {
    return "Normal";
}

//Destructor
NormalMode::~NormalMode() {
    
}