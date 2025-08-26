#include "Student.h"
#include <sstream>
#include <iomanip>
#include <limits>
namespace seneca {
    Student::Student(std::istream& in) {
        // Read and ignore the tag since it's already used for object creation decision
        char tag;
        in >> tag >> std::ws;

        getline(in, m_name, ',');
        in >> m_age;
        in.ignore(std::numeric_limits<std::streamsize>::max(), ',');
        getline(in, m_id, ',');
        in >> m_count;
        in.ignore();

        m_courses = new std::string[m_count];
        for (int i = 0; i < m_count; ++i)
        {
            if (i < m_count - 1)
            {
                getline(in, m_courses[i], ',');
            }
            else
            {
                getline(in, m_courses[i]);
            }
        }
    }

    Student::~Student() {
        delete[] m_courses;
    }

    void Student::display(std::ostream& out) const {
        out << "| Student   | " << std::left << std::setw(10) << m_id << "| "
            << std::setw(20) << m_name << "| " << std::setw(3) << m_age << "| ";
        for (int i = 0; i < m_count; ++i)
        {
            out << m_courses[i];
            if (i < m_count - 1) out << ", ";
        }
        out << std::endl;
    }

    std::string Student::status() const {
        return "Student";
    }

    void Student::readCourses(std::istream& in) {
        std::string courseList;
        std::getline(in, courseList);
        std::istringstream courseStream(courseList);
        for (int i = 0; i < m_count; ++i)
        {
            std::getline(courseStream, m_courses[i], ',');
        }
    }
    std::string Student::name() const {
        return m_name;
    }

    std::string Student::age() const {
        return std::to_string(m_age); // Assuming m_age is an int
    }

    std::string Student::id() const {
        return m_id;
    }

}
