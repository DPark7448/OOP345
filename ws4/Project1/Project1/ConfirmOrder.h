#ifndef SENECA_CONFIRMORDER_H
#define SENECA_CONFIRMORDER_H

#include "Toy.h"
#include <cstddef> 

namespace seneca {

    class ConfirmOrder {
    private:
        const Toy** toys;
        size_t toyCount;

    public:
        ConfirmOrder();
        ConfirmOrder(const ConfirmOrder& src);
        ConfirmOrder& operator=(const ConfirmOrder& src);
        ConfirmOrder(ConfirmOrder&& src) noexcept;
        ConfirmOrder& operator=(ConfirmOrder&& src) noexcept;
        ~ConfirmOrder();

        ConfirmOrder& operator+=(const Toy& toy);
        ConfirmOrder& operator-=(const Toy& toy);

        friend std::ostream& operator<<(std::ostream& out, const ConfirmOrder& order);
    };

}

#endif 
