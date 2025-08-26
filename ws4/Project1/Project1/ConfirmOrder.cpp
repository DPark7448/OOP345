#include "ConfirmOrder.h"
#include <iostream>
#include <algorithm> 

namespace seneca {

    ConfirmOrder::ConfirmOrder() : toys(nullptr), toyCount(0) {}

    ConfirmOrder::ConfirmOrder(const ConfirmOrder& src) : toyCount(src.toyCount) {
        toys = new const Toy * [toyCount];
        std::copy(src.toys, src.toys + toyCount, toys);
    }

    ConfirmOrder& ConfirmOrder::operator=(const ConfirmOrder& src) {
        if (this != &src)
        {
            delete[] toys;
            toyCount = src.toyCount;
            toys = new const Toy * [toyCount];
            std::copy(src.toys, src.toys + toyCount, toys);
        }
        return *this;
    }

    ConfirmOrder::ConfirmOrder(ConfirmOrder&& src) noexcept : toys(src.toys), toyCount(src.toyCount) {
        src.toys = nullptr;
        src.toyCount = 0;
    }

    ConfirmOrder& ConfirmOrder::operator=(ConfirmOrder&& src) noexcept {
        if (this != &src)
        {
            delete[] toys;
            toys = src.toys;
            toyCount = src.toyCount;
            src.toys = nullptr;
            src.toyCount = 0;
        }
        return *this;
    }

    ConfirmOrder::~ConfirmOrder() {
        delete[] toys;
    }

    ConfirmOrder& ConfirmOrder::operator+=(const Toy& toy) {
        for (size_t i = 0; i < toyCount; ++i)
        {
            if (toys[i] == &toy)
            {
                return *this; 
            }
        }

        const Toy** temp = new const Toy * [toyCount + 1];
        for (size_t i = 0; i < toyCount; ++i)
        {
            temp[i] = toys[i];
        }
        temp[toyCount] = &toy;
        ++toyCount;
        delete[] toys;
        toys = temp;
        return *this;
    }

    ConfirmOrder& ConfirmOrder::operator-=(const Toy& toy) {
        size_t index = toyCount;
        for (size_t i = 0; i < toyCount; ++i)
        {
            if (toys[i] == &toy)
            {
                index = i;
                break;
            }
        }

        if (index < toyCount)
        { 
            const Toy** temp = new const Toy * [toyCount - 1];
            for (size_t i = 0, j = 0; i < toyCount; ++i)
            {
                if (i != index)
                {
                    temp[j++] = toys[i];
                }
            }
            --toyCount;
            delete[] toys;
            toys = temp;
        }

        return *this;
    }

    std::ostream& operator<<(std::ostream& out, const ConfirmOrder& order) {
        out << "--------------------------\n";
        out << "Confirmations to Send\n";
        out << "--------------------------\n";
        if (order.toyCount == 0)
        {
            out << "There are no confirmations to send!\n";
        }
        else
        {
            for (size_t i = 0; i < order.toyCount; ++i)
            {
                out << *order.toys[i];
            }
        }
        out << "--------------------------\n";
        return out;
    }

}
