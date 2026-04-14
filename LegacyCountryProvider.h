#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

class LegacyCountryProvider {
public:
    std::string getCapitalByCsv(const std::string& countryName, const std::string& filePath) const {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open CSV file: " + filePath);
        }

        std::string line;
        std::getline(file, line);

        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string id, name, iso3, iso2, code, phone, capital;

            std::getline(ss, id, ',');
            if (ss.peek() == '"') {
                ss.get(); 
                std::getline(ss, name, '"');
                ss.get(); 
            }
            else {
                std::getline(ss, name, ',');
            }

            std::getline(ss, iso3, ',');
            std::getline(ss, iso2, ',');
            std::getline(ss, code, ',');
            std::getline(ss, phone, ',');
            std::getline(ss, capital, ',');

            if (name == countryName) {
                return capital;
            }
        }
        throw std::runtime_error("Country not found in CSV: " + countryName);
    }
};