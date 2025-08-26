#ifndef SENECA_CHILD_H
#define SENECA_CHILD_H

#include "Toy.h"
#include <string>

namespace seneca {

    class Child {
    private:
        std::string name;
        int age;
        const Toy** toys;
        size_t toyCount;

    public:
        Child(const std::string& name, int age, const Toy* toys[], size_t count);
        Child(const Child& src);
        Child& operator=(const Child& src);
        Child(Child&& src) noexcept;
        Child& operator=(Child&& src) noexcept;
        ~Child();

        size_t size() const;
        friend std::ostream& operator<<(std::ostream& out, const Child& child);
    };

}

#endif 
