#include "EasyMode.h"

//Constructor
EasyMode::EasyMode() {
    maxTries = 15;      // Most tries (easiest)
    SackCapacity = 25;   
}

//Get max tries
int EasyMode::getMaxTries() {
    return maxTries;  
}

//Get sack capacity
int EasyMode::getSackCapacity() {
    return SackCapacity;  
}

//Create Sack
Sack* EasyMode::createSack() {
    return new EasySack(SackCapacity);  
}

// Mode name
string EasyMode::getModeName() {
    return "Easy";
}

//Destructor
EasyMode::~EasyMode() {
    
}