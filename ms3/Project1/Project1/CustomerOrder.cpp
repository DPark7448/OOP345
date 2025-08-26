#include "CustomerOrder.h"
#include "Utilities.h"
#include <iomanip>
#include <algorithm>
#include <vector>

namespace seneca {
    size_t CustomerOrder::m_widthField = 0;

    CustomerOrder::CustomerOrder(const std::string& str) {
        Utilities temp;
        bool more = false;
        size_t pos = 0u;

        if (!str.empty())
        {
            m_name = temp.extractToken(str, pos, more);

            if (more)
            {
                m_product = temp.extractToken(str, pos, more);
            }

            std::vector<std::string> itemNames;
            while (more)
            {
                itemNames.push_back(temp.extractToken(str, pos, more));
            }

            m_cntItem = itemNames.size();
            m_lstItem = new Item * [m_cntItem];

            for (size_t i = 0; i < m_cntItem; ++i)
            {
                m_lstItem[i] = new Item(itemNames[i]);
            }

            if (m_widthField < temp.getFieldWidth())
            {
                m_widthField = temp.getFieldWidth();
            }
        }
    }

    CustomerOrder::CustomerOrder(CustomerOrder& src) {
        throw "Error!";
    }

    CustomerOrder::CustomerOrder(CustomerOrder&& src) noexcept {
        *this = std::move(src);
    }

    CustomerOrder& CustomerOrder::operator=(CustomerOrder&& src) noexcept {
        if (this != &src)
        {
            for (size_t i = 0; i < m_cntItem; ++i)
            {
                delete m_lstItem[i];
            }
            delete[] m_lstItem;

            m_name = std::move(src.m_name);
            m_product = std::move(src.m_product);
            m_cntItem = src.m_cntItem;
            m_lstItem = src.m_lstItem;

            src.m_cntItem = 0;
            src.m_lstItem = nullptr;
        }
        return *this;
    }

    CustomerOrder::~CustomerOrder() {
        for (size_t i = 0; i < m_cntItem; ++i)
        {
            delete m_lstItem[i];
        }
        delete[] m_lstItem;
    }

    bool CustomerOrder::isOrderFilled() const {
        for (size_t i = 0; i < m_cntItem; ++i)
        {
            if (!m_lstItem[i]->m_isFilled)
            {
                return false;
            }
        }
        return true;
    }

    bool CustomerOrder::isItemFilled(const std::string& itemName) const {
        for (size_t i = 0; i < m_cntItem; ++i)
        {
            if (m_lstItem[i]->m_itemName == itemName && !m_lstItem[i]->m_isFilled)
            {
                return false;
            }
        }
        return true;
    }

    void CustomerOrder::fillItem(Station& station, std::ostream& os)
    {
        for (size_t i = 0; i < m_cntItem; i++)
        {
            if (m_lstItem[i]->m_isFilled == false && m_lstItem[i]->m_itemName == station.getItemName())
            {
                if (station.getQuantity() > 0)
                {
                    m_lstItem[i]->m_serialNumber = station.getNextSerialNumber();
                    m_lstItem[i]->m_isFilled = true;
                    station.updateQuantity();
                    os << std::setw(11) << std::right;
                    os << "Filled " << m_name << ", " << m_product << " [" << m_lstItem[i]->m_itemName << "]" << std::endl;
                    break;
                }
                else
                {
                    os << "    Unable to fill " << m_name << ", " << m_product << " [" << m_lstItem[i]->m_itemName << "]" << std::endl;
                }
            }
        }
    }




    void CustomerOrder::display(std::ostream& os) const {
        os << m_name << " - " << m_product << std::endl;
        for (unsigned int i = 0; i < m_cntItem; i++)
        {
            os << std::right;
            os << "[" << std::setw(6) << std::setfill('0') << m_lstItem[i]->m_serialNumber << "] ";
            os << std::setw(m_widthField) << std::setfill(' ') << std::left << m_lstItem[i]->m_itemName << " - ";
            if (m_lstItem[i]->m_isFilled) os << "FILLED" << std::endl;
            else os << "TO BE FILLED" << std::endl;
        }
    }
}
