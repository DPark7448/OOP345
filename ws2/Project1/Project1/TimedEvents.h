#ifndef SENECA_TIMEDEVENTS_H
#define SENECA_TIMEDEVENTS_H

#include <chrono>
#include <string>

namespace seneca {
    const int MAX_EVENTS = 10;

    struct Event {
        std::string eventName;
        std::string unitsOfTime;
        std::chrono::steady_clock::duration duration;
    };

    class TimedEvents {
        int numRecords{ 0 };
        std::chrono::steady_clock::time_point startTime;
        std::chrono::steady_clock::time_point endTime;
        Event events[MAX_EVENTS];

    public:
        TimedEvents() = default;
        void startClock();
        void stopClock();
        void addEvent(const char* eventName);
        friend std::ostream& operator<<(std::ostream& os, const TimedEvents& events);
    };
}

#endif // SENECA_TIMEDEVENTS_H
