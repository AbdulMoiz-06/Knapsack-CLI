#pragma once

#include "Item.h"

class Sack {
protected:
    int capacity;        
    int currentWeight;   

public:
    Sack(int cap);

	//Virtual functions 
    virtual bool addItem(Item* item) = 0;           
    virtual bool swapTop(Item* newItem) = 0;        
    virtual Item* removeTop() = 0;                  
    virtual Item* getTop() = 0;                     
    virtual int getTotalWorth() = 0;                
    virtual int getItemCount() = 0;                 
    virtual bool isEmpty() = 0;                     
    virtual void displaySack() = 0;                 

    int getRemainingCapacity();     
    int getCurrentWeight();          
    int getCapacity();              
    int getCapacityPercentage();    

    // Virtual destructor 
    virtual ~Sack();
};