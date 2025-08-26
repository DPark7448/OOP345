
#include "TimedEvents.h"
#include <iostream>
#include <iomanip>

namespace seneca {
    void TimedEvents::startClock() {
        startTime = std::chrono::steady_clock::now();
    }

    void TimedEvents::stopClock() {
        endTime = std::chrono::steady_clock::now();
    }

    void TimedEvents::addEvent(const char* eventName) {
        if (numRecords < MAX_EVENTS)
        {
            events[numRecords].eventName = eventName;
            events[numRecords].unitsOfTime = "nanoseconds";
            events[numRecords].duration = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime);
            ++numRecords;
        }
    }

    std::ostream& operator<<(std::ostream& os, const TimedEvents& obj) {
        os << "--------------------------\nExecution Times:\n--------------------------\n";
        for (int i = 0; i < obj.numRecords; ++i)
        {
            os << std::left << std::setw(21) << obj.events[i].eventName
                << std::right << std::setw(13) << obj.events[i].duration.count()
                << " " << obj.events[i].unitsOfTime << '\n';
        }
        os << "--------------------------\n";
        return os;
    }
}
