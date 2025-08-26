#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include <string>

namespace seneca {
    class Student : public Person {
        std::string m_name;
        int m_age;
        std::string m_id;
        std::string* m_courses;
        int m_count;
    public:
        Student(std::istream& in);
        ~Student();
        Student(const Student& other) = delete;
        Student& operator=(const Student& other) = delete;
        virtual void display(std::ostream& out) const override;
        virtual std::string status() const override;
        virtual std::string name() const override;
        virtual std::string age() const override;
        virtual std::string id() const override;
    private:
        void readCourses(std::istream& in);
    };
}

#endif // STUDENT_H
