#include "Inventory.hpp"

std::ostream& operator<<(std::ostream& out, const InventoryItem& item) {
    out << item.GetId() << " " << item.GetName();
    return out;
}

bool operator<(const InventoryItem& a, const InventoryItem& b){
    return a.GetId() < b.GetId();
}

bool operator==(const InventoryItem& a, const InventoryItem& b) {
    return a.GetId() == b.GetId();
}