#include "Item.h"
#include <iostream>
#include <cstdlib>
#include <map>
#include <vector>

using namespace std;

map<string, vector<int>> itemRanges = {
    {"Common",    {3, 6, 20, 40}},        // Weight and worth ranges
    {"Rare",      {2, 6, 30, 50}},       
    {"Epic",      {2, 5, 40, 60}},      
    {"Legendary", {1, 4, 50, 70}},    
    {"Gem",       {1, 3, 100, 120}},      
    {"Trap",      {4, 8, 10, 20}}      
};

map<string, vector<string>> itemNames = {
    {"Common", {
        "Rusty Sword", "Wooden Shield", "Iron Axe", "Bronze Helmet", "Leather Boots",
        "Simple Ring", "Old Dagger", "Copper Coin", "Stone Hammer", "Clay Pot",
        "Worn Gloves", "Torn Map", "Basic Rope", "Cracked Bottle", "Small Pouch"
    }},
    {"Rare", {
        "Silver Sword", "Steel Shield", "Emerald Ring", "Sapphire Amulet", "Crystal Wand",
        "Enchanted Bow", "Mystic Staff", "Dragon Scale", "Phoenix Feather", "Moonstone",
        "Golden Chalice", "Ivory Horn", "Silk Cloak", "Rune Stone", "Magic Scroll"
    }},
    {"Epic", {
        "Flaming Sword", "Diamond Shield", "Celestial Armor", "Thunder Hammer", "Ice Staff",
        "Dragon Fang", "Angel Wings", "Demon Horn", "Titan Gauntlet", "Lightning Blade",
        "Ancient Crown", "Sacred Relic", "Legendary Bow", "Mythic Spear", "Eternal Ring"
    }},
    {"Legendary", {
        "Dragon's Heart", "Phoenix Crown", "Infinity Stone", "Sword of Destiny", "Crown of Kings", "Godslayer Blade",
        "Eternal Flame", "World Tree Branch", "Celestial Orb", "Divine Armor"
    }},
    {"Gem", {
        "Ruby Gem", "Diamond Gem", "Emerald Gem", "Sapphire Gem", "Amethyst Gem", "Star Gem",
    }},
    {"Trap", {
        "Cursed Box", "Poison Vial", "Explosive Barrel", "Haunted Mirror", "Trapped Coin", "Cursed Ring", 
        "Rigged Container", "False Treasure"
    }}
};

Item::Item(string itemType) {
    type = itemType;

    // Validation check
    if (itemRanges.find(itemType) != itemRanges.end()) {
        
        vector<int> ranges = itemRanges[itemType];
        int minWeight = ranges[0];   
        int maxWeight = ranges[1];   
        int minWorth = ranges[2];    
        int maxWorth = ranges[3];    

        // Generate random weight
        weight = minWeight + (rand() % (maxWeight - minWeight + 1));

        // Generate random worth 
        worth = minWorth + (rand() % (maxWorth - minWorth + 1));

        // Get Random item name
        vector<string> names = itemNames[itemType];
        int randomIndex = rand() % names.size();  
        name = names[randomIndex];

    }
    else {
        // item validation
        weight = 1;
        worth = 0;
        name = "Unknown Item";
    }
}

string Item::getName() {
    return name;
}

int Item::getWeight() {
    return weight;
}

int Item::getWorth() {
    return worth;
}

string Item::getType() {
    return type;
}

void Item::displayItem() {
	cout << name << " [" << type << "]" << endl; //type hidden
    cout << "Weight: " << weight << " kg | Worth: " << worth << " points" << endl; //points hidden
}

bool Item::isTrap() {
    return (type == "Trap");
}

bool Item::isGem() {
    return (type == "Gem");
}

Item::~Item() {
}