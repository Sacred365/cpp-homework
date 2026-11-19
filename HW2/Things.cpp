#include "Things.hpp"

#include "Errors.hpp"

Helmet::Helmet(std::string id, std::string name): InventoryItem(id, name) {}

std::string Helmet::GetId() const {
    return id_;
}

std::string Helmet::GetName() const {
    return name_;
}

std::string Helmet::Describe() const {
    return "Helmet: " + name_;
}





Dock::Dock(std::string id, std::string name, double energy)
    : InventoryItem(id, name), energy_{energy} {
    if (energy < 0) {
        throw InvalidArguments();
    }
}

std::string Dock::GetId() const {
    return id_;
}

std::string Dock::GetName() const {
    return name_;
}

std::string Dock::Describe() const {
    return "Dock: " + name_;
}

double Dock::DailyEnergy() const {
    return energy_;
}
double Dock::EnergyUse() const {
    return DailyEnergy();
}

Reflector::Reflector(std::string id, std::string name)
    : InventoryItem(id, name) {}

std::string Reflector::GetId() const {
    return id_;
}

std::string Reflector::GetName() const {
    return name_;
}

std::string Reflector::Describe() const {
    return "Reflector: " + name_;
}
