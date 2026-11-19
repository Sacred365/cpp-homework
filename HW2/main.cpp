#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

#include "Errors.hpp"
#include "Fleet.hpp"
#include "Things.hpp"
#include "Transport.hpp"

void CheckEnd(std::istringstream& input) {
    std::string extra;
    if (input >> extra) {
        throw InvalidArguments();
    }
}

void AddCommand(std::istringstream& input, Fleet& fleet) {
    std::string type;
    std::string id;
    std::string name;
    if (!(input >> type >> id >> name)) {
        throw InvalidArguments();
    }

    std::unique_ptr<InventoryItem> item;
    if (type == "scooter" || type == "ebike") {
        double energy;
        int score;
        if (!(input >> energy >> score)) {
            throw InvalidArguments();
        }
        CheckEnd(input);
        if (type == "scooter") {
            item = std::make_unique<EScooter>(id, name, energy, score);
        } else {
            item = std::make_unique<EBike>(id, name, energy, score);
        }
    } else if (type == "bike") {
        int score;
        if (!(input >> score)) {
            throw InvalidArguments();
        }
        CheckEnd(input);
        item = std::make_unique<Bike>(id, name, score);
    } else if (type == "dock") {
        double energy;
        if (!(input >> energy)) {
            throw InvalidArguments();
        }
        CheckEnd(input);
        item = std::make_unique<Dock>(id, name, energy);
    } else if (type == "helmet" || type == "reflector") {
        CheckEnd(input);
        if (type == "helmet") {
            item = std::make_unique<Helmet>(id, name);
        } else {
            item = std::make_unique<Reflector>(id, name);
        }
    } else {
        throw InvalidArguments();
    }
    fleet.Add(std::move(item));
}

int main() {
    Fleet fleet;
    std::string line;
    while (std::getline(std::cin, line)) {
        try {
            std::istringstream input(line);
            std::string command;
            if (!(input >> command)) {
                continue;
            }
            if (command == "add") {
                AddCommand(input, fleet);
            } else if (command == "focus" || command == "remove" ||
                       command == "describe") {
                std::string id;
                if (!(input >> id)) {
                    throw InvalidArguments();
                }
                CheckEnd(input);
                if (command == "focus") {
                    fleet.Focus(id);
                } else if (command == "remove") {
                    fleet.Remove(id);
                } else {
                    fleet.Describe(id);
                }
            } else {
                CheckEnd(input);
                if (command == "list") {
                    fleet.PrintList();
                } else if (command == "novice") {
                    fleet.PrintNovice();
                } else if (command == "energy") {
                    std::cout << std::fixed << std::setprecision(1)
                              << fleet.TotalEnergy() << '\n';
                } else if (command == "count") {
                    std::cout << fleet.Count() << '\n';
                } else if (command == "count_novice") {
                    std::cout << fleet.CountNovice() << '\n';
                } else if (command == "show_focus") {
                    fleet.ShowFocus();
                } else if (command == "quit") {
                    break;
                } else {
                    throw InvalidArguments();
                }
            }
        } catch (const std::exception& error) {
            std::cout << "error: " << error.what() << '\n';
        }
    }
}
