// Utilities.cpp
#include "Utilities.h"
#include "Employee.h"
#include <sstream>
#include <cctype>
#include "Student.h"
#include "Professor.h"
#include <limits>
namespace seneca {
    Person* buildInstance(std::istream& in) {
        char tag;
        in >> std::ws >> tag; // Whitespace skipping and tag reading

        switch (tolower(tag))
        {
        case 'e':
            in.putback(tag); // Put the tag back for Employee's constructor
            return new Employee(in);
        case 's':
            in.putback(tag); // Put the tag back for Student's constructor
            return new Student(in);
        case 'p':
            in.putback(tag); // Put the tag back for Professor's constructor
            return new Professor(in);
        default:
            std::cerr << "Invalid TAG\n";
            // Handle invalid tag, possibly by skipping the line
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return nullptr;
        }
    }

}
