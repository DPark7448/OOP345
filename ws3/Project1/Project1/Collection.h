#ifndef SENECA_COLLECTION_H
#define SENECA_COLLECTION_H

#include <iostream>
#include <iomanip>
#include "Pair.h"

namespace seneca {

    template <typename T, int CAPACITY>
    class Collection {
        T items[CAPACITY];
        int numItems = 0;
        static T dummyObject; 
    public:
        Collection() = default;

        int size() const { return numItems; }


        void display(std::ostream& os = std::cout) const {
            os << "----------------------\n"
                << "| Collection Content |\n"
                << "----------------------\n";
            for (int i = 0; i < numItems; ++i)
            {
                os << items[i] << '\n';
            }
            os << "----------------------\n";
        }

        virtual bool add(const T& item) {
            if (numItems < CAPACITY)
            {
                items[numItems++] = item;
                return true;
            }
            return false;
        }

        const T& operator[](int index) const {
            if (index >= 0 && index < numItems)
            {
                return items[index];
            }
            return dummyObject; 
        }

        virtual ~Collection() {}


    };

    template<typename T, int CAPACITY>
    T Collection<T, CAPACITY>::dummyObject = T{}; 
    template <>
    Pair Collection<Pair, 100>::dummyObject("No Key", "No Value");

} // namespace seneca

#endif // SENECA_COLLECTION_H
