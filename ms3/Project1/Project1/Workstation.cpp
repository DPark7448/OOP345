#include "Workstation.h"
#include "Station.h"
#include "CustomerOrder.h"

namespace seneca {
    std::deque<CustomerOrder> g_pending;
    std::deque<CustomerOrder> g_completed;
    std::deque<CustomerOrder> g_incomplete;

    Workstation::Workstation(const std::string& str) : Station(str) {}

    void Workstation::fill(std::ostream& os) {
        if (!m_orders.empty())
            m_orders.front().fillItem(*this, os);
    }

    bool Workstation::attemptToMoveOrder() {
        if (!m_orders.empty() &&
            (m_orders.front().isOrderFilled() || m_orders.front().isItemFilled(getItemName()) || getQuantity() < 1))
        {
            if (m_nextWorkStation)
            {
                *m_nextWorkStation += std::move(m_orders.front());
            }
            else if (m_orders.front().isOrderFilled())
            {
                g_completed.push_back(std::move(m_orders.front()));
            }
            else
            {
                g_incomplete.push_back(std::move(m_orders.front()));
            }
            m_orders.pop_front();
            return true;
        }
        return false;
    }

    void Workstation::setNextStation(Workstation* station) {
        m_nextWorkStation = station;
    }

    Workstation* Workstation::getNextStation() const {
        return m_nextWorkStation;
    }

    void Workstation::display(std::ostream& os) const {
        os << getItemName() << " --> " << (m_nextWorkStation ? m_nextWorkStation->getItemName() : "End of Line") << std::endl;
    }


    Workstation& Workstation::operator+=(CustomerOrder&& newOrder) {
        m_orders.push_back(std::move(newOrder));
        return *this;
    }
}