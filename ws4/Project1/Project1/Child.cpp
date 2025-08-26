#include "Child.h"
#include <iostream>

namespace seneca {

    Child::Child(const std::string& name, int age, const Toy* toys[], size_t count) : name(name), age(age), toyCount(count) {
        this->toys = new const Toy * [count];
        for (size_t i = 0; i < count; ++i)
        {
            this->toys[i] = new Toy(*toys[i]); 
        }
    }

    Child::Child(const Child& src) : name(src.name), age(src.age), toyCount(src.toyCount) {
        toys = new const Toy * [toyCount];
        for (size_t i = 0; i < toyCount; ++i)
        {
            toys[i] = new Toy(*src.toys[i]); 
        }
    }

    Child& Child::operator=(const Child& src) {
        if (this != &src)
        {
            for (size_t i = 0; i < toyCount; ++i)
            {
                delete toys[i]; 
            }
            delete[] toys;

            name = src.name;
            age = src.age;
            toyCount = src.toyCount;
            toys = new const Toy * [toyCount];
            for (size_t i = 0; i < toyCount; ++i)
            {
                toys[i] = new Toy(*src.toys[i]); 
            }
        }
        return *this;
    }

    Child::~Child() {
        for (size_t i = 0; i < toyCount; ++i)
        {
            delete toys[i]; 
        }
        delete[] toys;
    }


    Child::Child(Child&& src) noexcept
        : name(std::move(src.name)), age(src.age), toys(src.toys), toyCount(src.toyCount) {
        src.age = 0; 
        src.toys = nullptr; 
        src.toyCount = 0; 
    }

    Child& Child::operator=(Child&& src) noexcept {
        if (this != &src)
        {
            delete[] toys; 

            name = std::move(src.name);
            age = src.age;
            toys = src.toys;
            toyCount = src.toyCount;

            src.age = 0; 
            src.toys = nullptr; 
            src.toyCount = 0; 
        }
        return *this;
    }

    

    size_t Child::size() const {
        return toyCount;
    }

    std::ostream& operator<<(std::ostream& out, const Child& child) {
        static size_t callCnt = 0;
        ++callCnt;
        out << "--------------------------\n";
        out << "Child " << callCnt << ": " << child.name << " " << child.age << " years old:\n";
        out << "--------------------------\n";
        if (child.toyCount == 0)
        {
            out << "This child has no toys!\n";
        }
        else
        {
            for (size_t i = 0; i < child.toyCount; ++i)
            {
                out << *child.toys[i];
            }
        }
        out << "--------------------------\n";
        return out;
    }

}
