#include "JsonAdapter.h"
#include <stdexcept>

using json = nlohmann::json;

JsonAdapter::JsonAdapter(std::string path)
    : jsonPath(std::move(path)),
    legacyProvider(std::make_unique<LegacyCountryProvider>())
{
    convertJsonToCsv(jsonPath, "countries.csv");
}

void JsonAdapter::convertJsonToCsv(const std::string& jsonFile, const std::string& csvFile) {
    std::ifstream in(jsonFile);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open JSON file: " + jsonFile);
    }

    json j;
    in >> j;

    std::ofstream out(csvFile);
    if (!out.is_open()) {
        throw std::runtime_error("Cannot create CSV file: " + csvFile);
    }

    for (const auto& item : j) {
        out << item["id"] << ","
            << item["name"] << ","
            << item["iso3"] << ","
            << item["iso2"] << ","
            << item["numeric_code"] << ","
            << item["phonecode"] << ","
            << item["capital"] << "\n";
    }
}

std::string JsonAdapter::getCapital(const std::string& countryName) {
    return legacyProvider->getCapitalByCsv(countryName, "countries.csv");
}