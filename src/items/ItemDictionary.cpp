//
// Created by irq3 on 18.12.2026.
//

#pragma once

#include <map>
#include "item.hpp"

class ItemDictionary {
    int counter = 0;
    void registerItem(item item_) {
        this->items.insert_or_assign(counter,item_);
        this->counter++;
    }

    ItemDictionary() {
        registerItem(item{"Wood",TEXTURES::WOOD}.setDamage(10).setStacking(100));
    };

public:
    std::map<int,item> items{};
    static ItemDictionary& item_dictionary() {
        static ItemDictionary inst;
        return inst;
    }
    item* getItem(std::string name) {
        for (auto& [i,item] : items) {
            if (item.name==name) {
                return &item;
            }
        }
        return nullptr;
    }
    int getId(item* item) {
        for (auto& [i,item_]:items) {
            if (item->name==item_.name) {
                return i;
            }
        }
    }

};
