#include <iomanip>
#include "Pair.h"

namespace seneca {

    Pair::Pair() : m_key(""), m_value("") {} 

    Pair::Pair(const std::string& key, const std::string& value) : m_key(key), m_value(value) {} 
    const std::string& Pair::getKey() const {
        return m_key;
    }

    

    const std::string& Pair::getValue() const {
        return m_value;
    }

    bool Pair::operator==(const Pair& other) const {
        return m_key == other.m_key;
    }

    std::ostream& operator<<(std::ostream& out, const Pair& pair) {
        out << std::right << std::setw(20) << pair.m_key << ": " << std::left << pair.m_value;
        return out;
    }

} // namespace seneca
