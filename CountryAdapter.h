#pragma once
#include "ICountryLookup.h"
#include "LegacyCountryProvider.h"
#include <nlohmann/json.hpp> 
#include <fstream>

class CountryAdapter : public ICountryLookup {
private:
    std::unique_ptr<LegacyCountryProvider> m_legacyProvider;
    std::string m_jsonPath;

public:
    CountryAdapter(std::string jsonPath)
        : m_jsonPath(std::move(jsonPath)),
        m_legacyProvider(std::make_unique<LegacyCountryProvider>()) {
    }

    std::string getCapital(const std::string& countryName) override {

        std::ifstream file(m_jsonPath);
        if (file.is_open()) {
            std::cout << "[Adapter] Reading from JSON file: " << m_jsonPath << "\n";
        }

        return m_legacyProvider->getCapitalByCsv(countryName, "countries.csv");
    }
};