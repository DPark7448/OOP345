#ifndef SENECA_COLLEGE_H
#define SENECA_COLLEGE_H

#include "Person.h"
#include <vector>
#include <list>
#include <iostream>

namespace seneca {
    class College {
        std::vector<Person*> m_persons;

    public:
        College();
        ~College();

        College(const College&) = delete;
        College& operator=(const College&) = delete;

        College& operator+=(Person* thePerson);
        void display(std::ostream& out) const;

        template <typename T>
        void select(const T& test, std::list<const Person*>& persons) const {
            for (auto& person : m_persons)
            {
                if (test(person))
                {
                    persons.push_back(person);
                }
            }
        }
    };
}

#endif // SENECA_COLLEGE_H
