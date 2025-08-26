/*
Daniel Park
180465213
dpark39@myseneca.ca

I completed code on my own

*/

#define _CRT_SECURE_NO_WARNINGS
#include "event.h"
#include <iomanip>
#include <string>
using namespace std;

namespace seneca {
    int Event::m_count = 0;
    size_t g_sysClock = 0;

    Event::Event() : m_description(""), m_startTime(0) {}

    Event::Event(const Event& src) : m_description(src.m_description), m_startTime(src.m_startTime) {}

    Event& Event::operator=(const Event& src) {
        if (this != &src)
        {
            m_description = src.m_description;
            m_startTime = src.m_startTime;
        }
        return *this;
    }

    string formatTime(size_t time) {
        size_t hours = time / 3600;
        size_t minutes = (time % 3600) / 60;
        size_t seconds = time % 60;
        string formattedTime;
        formattedTime.append((hours < 10 ? "0" : "") + to_string(hours) + ":");
        formattedTime.append((minutes < 10 ? "0" : "") + to_string(minutes) + ":");
        formattedTime.append((seconds < 10 ? "0" : "") + to_string(seconds));
        return formattedTime;
    }

    void Event::display() {
        cout << setw(2) << ++m_count << ". ";
        if (m_description.empty())
        {
            cout << "| No Event |";
        }
        else
        {
            cout << formatTime(m_startTime) << " => " << m_description;
        }
        cout << endl;
    }

    void Event::set(const char* description) {
        if (description && description[0])
        {
            m_description = description;
            m_startTime = g_sysClock; 
        }
        else
        {
            m_description = "";
        }
    }

    Event::~Event() {
        m_description.clear();
    }

} 
