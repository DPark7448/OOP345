#ifndef SENECA_PAIR_H
#define SENECA_PAIR_H

#include <iostream>
#include <string>

namespace seneca {

    class Pair {
        std::string m_key;
        std::string m_value;

    public:
        Pair(); 
        Pair(const std::string& key, const std::string& value); 
        void markAsNoKeyValue();
        const std::string& getKey() const;
        const std::string& getValue() const;
        
        bool operator==(const Pair& other) const;

        friend std::ostream& operator<<(std::ostream& out, const Pair& pair);
    };

} 

#endif // SENECA_PAIR_H
