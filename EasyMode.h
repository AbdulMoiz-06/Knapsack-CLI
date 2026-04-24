#pragma once

#include "GameMode.h"
#include "EasySack.h"  

class EasyMode : public GameMode {
public:
    
    EasyMode();

    int getMaxTries() override;
    int getSackCapacity() override;
    Sack* createSack() override;
    string getModeName() override;

    ~EasyMode();
};