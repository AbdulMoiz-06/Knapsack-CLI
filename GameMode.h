#pragma once

#include "Sack.h"  

class GameMode {
protected:
    int maxTries;      
    int SackCapacity;   

public:
    GameMode();

    virtual int getMaxTries() = 0;          
    virtual int getSackCapacity() = 0;       
    virtual Sack* createSack() = 0;           
    virtual string getModeName() = 0;        

    void displayModeInfo();  

    virtual ~GameMode();
};