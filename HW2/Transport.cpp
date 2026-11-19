#include "Transport.hpp"

#include <utility>
#include "Errors.hpp"

Transport::Transport(std::string id, std::string name, int score)
    : InventoryItem(id, name), score_simple_{score} {
    if (score < 1 || score > 10) {
        throw InvalidArguments();
    }
}
bool Transport::IsNewFriendly() const{
    return score_simple_ >= 6;
}

int Transport::GetScore() const {
    return score_simple_;
}
std::string Transport::GetId() const{
    return id_;
}
std::string Transport::GetName() const{
    return name_;
}




Bike::Bike(std::string id, std::string name, int score):Transport(id, name, score){}

std::string Bike::Describe() const {
  return "Bike: " + name_;
}




EScooter::EScooter(std::string id, std::string name, double energy, int score)
    : Transport(id, name, score), energy_{energy} {
    if (energy < 0) {
        throw InvalidArguments();
    }
}

double EScooter::DailyEnergy() const {
  return energy_;
}

std::string EScooter::Describe() const {
    if (spec_) {
        return "ElectricScooter: " + spec_->model_name;
    }
    return "ElectricScooter: " + name_;
}
double EScooter::EnergyUse() const {
    return DailyEnergy();
}




EBike::EBike(std::string id, std::string name, double energy, int score)
    : Transport(id, name, score), energy_{energy} {
    if (energy < 0) {
        throw InvalidArguments();
    }
}

double EBike::DailyEnergy() const {
  return energy_;
}

std::string EBike::Describe() const {
  return "ElectricBike: " + name_;
}

double EBike::EnergyUse() const {
    return DailyEnergy();
}

void EScooter::SetModelSpec(std::shared_ptr<const ModelSpec> spec) {
    spec_ = std::move(spec);
}
