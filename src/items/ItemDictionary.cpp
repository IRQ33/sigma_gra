//
// Created by irq3 on 18.12.2026.
//

#pragma once

#include <map>
#include <ranges>

#include "item.hpp"

class ItemDictionary {
    int counter = 0;
    void registerItem(item item_) {
        this->items.insert_or_assign(counter,item_);
        this->counter++;
    }

    ItemDictionary() {
        registerItem(item{"Wood",TEXTURES::WOOD}.setDamage(10).setStacking(100));
        registerItem(item{"Fish",TEXTURES::FISH}.setStacking(20).setEatable(true));
        registerItem(item{"Random something",TEXTURES::CRISPS}.setStacking(20).setEatable(true));
    };

public:
    std::map<int,item> items{};
    static ItemDictionary& item_dictionary() {
        static ItemDictionary inst;
        return inst;
    }
    item* getItem(std::string& name) {
        for (auto &item: items | std::views::values) {
            if (item.name==name) {
                return &item;
            }
        }
        return nullptr;
    }
    int getId(const item* item) {
        for (auto& [i,item_]:items) {
            if (item->name==item_.name) {
                return i;
            }
        }
        return -1;
    }

};
