#pragma once

#include "GameMode.h"
#include "DifficultSack.h"  /

class DifficultMode : public GameMode {
public:
   
    DifficultMode();

    int getMaxTries() override;
    int getSackCapacity() override;
    Sack* createSack() override;
    string getModeName() override;

    ~DifficultMode();
};