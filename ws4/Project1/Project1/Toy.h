#ifndef SENECA_TOY_H
#define SENECA_TOY_H

#include <iostream>
#include <string>

namespace seneca {

    class Toy {
    private:
        unsigned int orderId;
        std::string name; 
        int numItems;
        double price; 
        static constexpr double HST = 0.13; 

    public:
        Toy();

        Toy(const std::string& toy);

        void update(int numItems);

        friend std::ostream& operator<<(std::ostream& os, const Toy& toy);
    };

} 

#endif 
