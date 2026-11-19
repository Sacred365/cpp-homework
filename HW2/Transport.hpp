#pragma once

#include <memory>

#include "Inventory.hpp"

struct ModelSpec {
    std::string model_name;
};

class Transport: public InventoryItem {
    private:
        int score_simple_;
    public:
        Transport(std::string id, std::string name, int score);
        std::string GetId() const override;
        std::string GetName() const override;
        int GetScore() const;
        bool IsNewFriendly() const override;
};

class Bike: public Transport{
    public:
        Bike(std::string id, std::string name, int score);

        std::string Describe() const override;

};


class EScooter: public Transport, public EnergyConsumer{
private: 
    double energy_;
    std::shared_ptr<const ModelSpec> spec_;
public:
    EScooter(std::string id, std::string name, double energy, int score);
    void SetModelSpec(std::shared_ptr<const ModelSpec> spec);
    double DailyEnergy() const override;
    std::string Describe() const override;
    double EnergyUse() const override;

};

class EBike : public Transport, public EnergyConsumer {
private:
    double energy_;

public:
    EBike(std::string id, std::string name, double energy, int score);
    double DailyEnergy() const override;
    std::string Describe() const override;
    double EnergyUse() const override;
};