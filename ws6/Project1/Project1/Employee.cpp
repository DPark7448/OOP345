// Employee.cpp
#include "Employee.h"
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <iomanip>  
namespace seneca {
    Employee::Employee(std::istream& is) {
        std::string line, tag;
        std::getline(is, line);
        std::stringstream ss(line);
        std::getline(ss, tag, ',');
        if (tag != "e" && tag != "E")
        {
            throw std::invalid_argument("Invalid TAG");
        }
        std::getline(ss, m_name, ',');
        trim(m_name);
        std::string age;
        std::getline(ss, age, ',');
        m_age = std::stoi(age); // Add error checking
        std::getline(ss, m_id, ',');
        trim(m_id);
        // Validate m_id to start with 'E'
        if (m_id.empty() || m_id[0] != 'E')
        {
            throw std::invalid_argument(m_name + "++Invalid record!");
        }
    }


    std::string Employee::status() const {
        return "Employee";
    }

    std::string Employee::name() const {
        return m_name;
    }

    std::string Employee::id() const {
        return m_id;
    }

    std::string Employee::age() const {
        return std::to_string(m_age);
    }

    void Employee::display(std::ostream& out) const {
        out << "| " << std::left << std::setw(10) << "Employee" << "| "
            << std::setw(10) << m_id << "| " << std::setw(19) << m_name
            << "  | " << std::setw(3) << m_age << " |" << std::endl;
    }

    std::string& Employee::trim(std::string& str) {
        auto it1 = std::find_if(str.begin(), str.end(), [](char ch) { return !std::isspace(ch); });
        auto it2 = std::find_if(str.rbegin(), str.rend(), [](char ch) { return !std::isspace(ch); }).base();
        str = (it1 < it2 ? std::string(it1, it2) : std::string());
        return str;
    }

}
