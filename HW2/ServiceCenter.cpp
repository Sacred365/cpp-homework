#include "ServiceCenter.hpp"
#include "Errors.hpp"
void ServiceCenter::Check(const Transport& transport) const {
    std::string name {transport.GetName()};

    for (char& c : name) {
        if (c >= 'A' && c <= 'Z') {
            c = c - 'A' + 'a';
        }
    }
    
    if (name.find("broken") != std::string::npos) {
        throw ChekRejected();
    }
}