#pragma once

#include <vector>
#include "Item.h"

using namespace std;

class ItemMenuGenerator {
private:
    vector<vector<string>> itemPairs; 

    void GemTrap(vector<Item*>& menu);

public:
    ItemMenuGenerator();

    vector<Item*> generateMenu();

    void displayMenu(vector<Item*>& menu);

    void clearMenu(vector<Item*>& menu);

    ~ItemMenuGenerator();
};