#pragma once

#include "GameMode.h"
#include "NormalSack.h"  

class NormalMode : public GameMode {
public:
  
    NormalMode();

    int getMaxTries() override;
    int getSackCapacity() override;
    Sack* createSack() override;
    string getModeName() override;

    ~NormalMode();
};