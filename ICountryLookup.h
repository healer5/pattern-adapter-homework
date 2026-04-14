#pragma once
#include <string>
#include <memory>

class ICountryLookup {
public:
    virtual ~ICountryLookup() = default;
    virtual std::string getCapital(const std::string& countryName) = 0;
};