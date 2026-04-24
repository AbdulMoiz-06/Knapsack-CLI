#include "GameMode.h"
#include <iostream>

using namespace std;

//Constructor
GameMode::GameMode() {
    maxTries = 0;      
    SackCapacity = 0;   
}

//Display
void GameMode::displayModeInfo() {
    cout << "\n---------- MODE INFORMATION ----------" << endl;
    cout << "Mode: " << getModeName() << endl;
    cout << "Tries: " << getMaxTries() << endl;
    cout << "Bag Capacity: " << getSackCapacity() << " kg" << endl;
    cout << "----------------------------------------\n" << endl;
}

//Destructor
GameMode::~GameMode() {

}