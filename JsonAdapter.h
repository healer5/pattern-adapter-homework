#pragma once
#include "ICountryLookup.h"
#include "LegacyCountryProvider.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <memory>

class JsonAdapter : public ICountryLookup {
private:
    std::unique_ptr<LegacyCountryProvider> legacyProvider;
    std::string jsonPath;

    void convertJsonToCsv(const std::string& jsonFile, const std::string& csvFile);

public:
    JsonAdapter(std::string path);

    std::string getCapital(const std::string& countryName) override;
};