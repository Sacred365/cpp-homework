#pragma once

#include "Transport.hpp"

class ServiceCenter{
public:
    void Check(const Transport& transport) const;
};