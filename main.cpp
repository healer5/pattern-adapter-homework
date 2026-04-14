#include <iostream>
#include <memory>
#include "JsonAdapter.h"

int main() {
    try {
        std::unique_ptr<ICountryLookup> service =
            std::make_unique<JsonAdapter>("countries.json");

        std::string country;
        std::cout << "Enter country: ";
        std::getline(std::cin, country);

        std::string capital = service->getCapital(country);

        std::cout << "Capital: " << capital << std::endl;
    }
    catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
    }
}