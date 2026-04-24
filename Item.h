#pragma once

#include <string>
using namespace std;

class Item {
private:
    string name;
    int weight;
    int worth;
    string type;

public:
    Item(string itemType);

    string getName();
    int getWeight();
    int getWorth();
    string getType();

    void displayItem();
    bool isTrap();
    bool isGem();

    ~Item();
};