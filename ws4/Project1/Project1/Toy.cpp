#include "Toy.h"
#include <iomanip>
#include <sstream>

namespace seneca {

    Toy::Toy() : orderId(0), name(""), numItems(0), price(0.0) {}

    Toy::Toy(const std::string& toyStr) {
        std::istringstream toyStream(toyStr);
        std::string token;

        std::getline(toyStream, token, ':');
        orderId = std::stoul(token);

        std::getline(toyStream, name, ':');
        name.erase(0, name.find_first_not_of(" "));
        name.erase(name.find_last_not_of(" ") + 1);

        std::getline(toyStream, token, ':');
        numItems = std::stoi(token);

        std::getline(toyStream, token);
        price = std::stod(token);
    }

    void Toy::update(int newNumItems) {
        numItems = newNumItems;
    }

    std::ostream& operator<<(std::ostream& os, const seneca::Toy& toy) {
        double subtotal = toy.numItems * toy.price;
        double tax = subtotal * seneca::Toy::HST;
        double total = subtotal + tax;

        os << "Toy " << std::setw(7) << toy.orderId << ":"
            << std::right << std::setw(18) << toy.name
            << std::setw(3) << toy.numItems << " items"
            << std::right << std::setw(8) << std::fixed << std::setprecision(2) << toy.price << "/item  subtotal:"
            << std::right << std::setw(7) << subtotal << " tax:"
            << std::right << std::setw(6) << tax << " total:"
            << std::right << std::setw(7) << total << std::endl; 
        return os;
    }



} 
