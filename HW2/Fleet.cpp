
#include "Fleet.hpp"

#include <iostream>
#include <memory>
#include <utility>
#include <algorithm>
#include <vector>

#include "Errors.hpp"
#include "ServiceCenter.hpp"
#include "Transport.hpp"

void Fleet::Add(std::unique_ptr<InventoryItem> item) {
    if (!item || item->GetId().empty() || item->GetName().empty()) {
        throw InvalidArguments();
    }

    for (std::size_t i = 0; i < items_.Size(); ++i) {
        if (*items_[i]->item == *item) {
            throw FleetError("duplicate id");
        }
    }

    if (items_.Size() >= 1000) {
        throw FleetError("registry full");
    }

    const auto* transport = dynamic_cast<const Transport*>(item.get());
    if (transport != nullptr) {
        ServiceCenter service;
        service.Check(*transport);
    }

    auto* scooter = dynamic_cast<EScooter*>(item.get());
    if (scooter != nullptr) {
        std::string name = scooter->GetName();
        auto it = scooter_specs_.find(name);
        if (it == scooter_specs_.end()) {
            auto spec = std::make_shared<ModelSpec>(ModelSpec{name});
            it = scooter_specs_.emplace(name, spec).first;
        }
        scooter->SetModelSpec(it->second);
    }

    auto entry = std::make_shared<FleetEntry>();
    entry->item = std::move(item);

    items_.Add(std::move(entry));
}

void Fleet::Remove(const std::string& id) {
  for (std::size_t i = 0; i < items_.Size(); ++i) {
    if (items_[i]->item->GetId() == id) {
      items_.RemoveAt(i);
      return;
    }
  }

  throw FleetError("item not found");
}

void Fleet::Focus(const std::string& id) {
    for (std::size_t i = 0; i < items_.Size(); ++i) {
        if (items_[i]->item->GetId() == id) {
            focus_ = items_[i];
            return;
        }
    }

    throw FleetError("item not found");
}

void Fleet::ShowFocus() const {
    auto entry = focus_.lock();

    if (!entry) {
        std::cout << "expired\n";
        return;
    }

    std::cout << *entry->item << '\n';
}
double Fleet::TotalEnergy() const {
    return SumEnergy(items_, [](const std::shared_ptr<FleetEntry>& entry) {
        return entry->item->EnergyUse();
    });
}
void Fleet::PrintNovice() const {
    for (std::size_t i = 0; i < items_.Size(); ++i) {
        if (items_[i]->item->IsNewFriendly()) {
            std::cout << *items_[i]->item << '\n';
        }
    }
}
void Fleet::PrintList() const {
    std::vector<const InventoryItem*> sorted;

    for (std::size_t i = 0; i < items_.Size(); ++i) {
        sorted.push_back(items_[i]->item.get());
    }

    std::sort(sorted.begin(), sorted.end(),
              [](const InventoryItem* a, const InventoryItem* b) {
                  return *a < *b;
              });

    for (const InventoryItem* item : sorted) {
        std::cout << *item << '\n';
    }
}

std::size_t Fleet::Count() const {
    return items_.Size();
}

std::size_t Fleet::CountNovice() const {
    std::size_t count = 0;
    for (std::size_t i = 0; i < items_.Size(); ++i) {
        if (items_[i]->item->IsNewFriendly()) {
            ++count;
        }
    }
    return count;
}

void Fleet::Describe(const std::string& id) const {
    for (std::size_t i = 0; i < items_.Size(); ++i) {
        if (items_[i]->item->GetId() == id) {
            std::cout << items_[i]->item->Describe() << '\n';
            return;
        }
    }
    throw FleetError("item not found");
}
