#pragma once

#include <stdexcept>
#include <string>

class FleetError : public std::runtime_error {
public:
    explicit FleetError(const std::string& message): std::runtime_error(message) {}
};

class ChekRejected : public FleetError {
public:
    ChekRejected(): FleetError("Chek rejected") {}
};

class InvalidArguments : public FleetError {
public:
    InvalidArguments(): FleetError("invalid arguments") {}
};