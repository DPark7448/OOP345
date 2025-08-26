/*
Daniel Park
180465213
dpark39@myseneca.ca

I completed code on my own

*/
#ifndef SENECA_EVENT_H
#define SENECA_EVENT_H
#include <iostream>

namespace seneca {

    class Event {
        std::string m_description;
        size_t m_startTime;
        static int m_count;

    public:
        Event();
        Event(const Event& src);
        Event& operator=(const Event& src);
        ~Event();

        void display();
        void set(const char* description = nullptr);
    };

    extern size_t g_sysClock; 
} 

#endif 