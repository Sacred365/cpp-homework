#pragma once
#include<string>
#include <iostream>
#include "Errors.hpp"
class InventoryItem {
protected:
    const std::string id_;
    const std::string name_;
public:
    virtual std::string GetId() const = 0;
    virtual std::string GetName() const = 0;
    virtual std::string Describe() const = 0;

    InventoryItem(std::string id, std::string name): id_ {id}, name_ {name} {
        if (id_.empty() || name_.empty()) {
            throw InvalidArguments();
        }
    }
    virtual ~InventoryItem() = default;
    virtual double EnergyUse() const {
        return 0.0;
    }

    virtual bool IsNewFriendly() const {
        return false;
    }
};


std::ostream& operator<<(std::ostream& out, const InventoryItem& item);

bool operator<(const InventoryItem& a, const InventoryItem& b);

bool operator==(const InventoryItem& a, const InventoryItem& b);

class EnergyConsumer {
public:
    virtual double DailyEnergy() const = 0;
    virtual ~EnergyConsumer() = default;
};