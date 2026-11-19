#pragma once

#include "Inventory.hpp"

class Helmet: public InventoryItem{
public:
    Helmet(std::string id, std::string name);

    std::string GetId() const override;
    std::string GetName() const override;
    std::string Describe() const override;
};

class Dock: public InventoryItem, public EnergyConsumer{
private:
    double energy_;

public:
    Dock(std::string id, std::string name, double energy);

    std::string GetId() const override;
    std::string GetName() const override;
    std::string Describe() const override;
    double DailyEnergy() const override;
    double EnergyUse() const override;
};
class Reflector : public InventoryItem {
public:
    Reflector(std::string id, std::string name);
    std::string GetId() const override;
    std::string GetName() const override;
    std::string Describe() const override;
};
