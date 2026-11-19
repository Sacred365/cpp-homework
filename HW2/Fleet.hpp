#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include "Transport.hpp"

#include "Inventory.hpp"
#include "Registry.hpp"

struct FleetEntry {
    std::unique_ptr<InventoryItem> item;
};

class Fleet {
private:
    Registry<std::shared_ptr<FleetEntry>, 1000> items_;
    std::weak_ptr<FleetEntry> focus_;
    std::unordered_map<std::string,
                       std::shared_ptr<const ModelSpec>> scooter_specs_;

public:
    void Add(std::unique_ptr<InventoryItem> item);
    void Remove(const std::string& id);
    void Focus(const std::string& id);
    void ShowFocus() const;
    double TotalEnergy() const;
    void PrintNovice() const;
    void PrintList() const;
    std::size_t Count() const;
    std::size_t CountNovice() const;
    void Describe(const std::string& id) const;
};