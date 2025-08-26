#ifndef PROFESSOR_H
#define PROFESSOR_H

#include "Employee.h"

namespace seneca {
    class Professor : public Employee {
        std::string m_department;
    public:
        Professor(std::istream& in);
        virtual void display(std::ostream& out) const override;
        virtual std::string status() const override;
        std::string department() const;
    };
}

#endif // PROFESSOR_H
