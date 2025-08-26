#include "Professor.h"
#include <iomanip>
namespace seneca {
    Professor::Professor(std::istream& in) : Employee(in) {
        // Assuming Employee constructor reads up to employee ID
        getline(in, m_department);
    }

    void Professor::display(std::ostream& out) const {
        Employee::display(out); // Call base class display
        out << "| " << std::left << std::setw(20) << m_department << "| Professor" << std::endl;
    }

    std::string Professor::status() const {
        return "Professor";
    }

    std::string Professor::department() const {
        return m_department;
    }
}
