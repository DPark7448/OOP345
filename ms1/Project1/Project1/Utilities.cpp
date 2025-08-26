#include "Utilities.h"
#include <algorithm>
#include <cctype>
#include <locale>

namespace seneca {

    char Utilities::m_delimiter = '|'; 

    void Utilities::setFieldWidth(size_t newWidth) {
        m_widthField = newWidth;
    }

    size_t Utilities::getFieldWidth() const {
        return m_widthField;
    }

    std::string Utilities::extractToken(const std::string& str, size_t& next_pos, bool& more) {
        more = false; 
        if (next_pos >= str.length()) return ""; 

        auto start = str.find_first_not_of(m_delimiter, next_pos);
        if (start == std::string::npos || str[next_pos] == m_delimiter)
        {
            throw std::out_of_range("ERROR: No token.");
        }

        auto end = str.find(m_delimiter, start);
        more = end != std::string::npos;
        next_pos = more ? end + 1 : end;

        if (start == next_pos)
        {
            throw std::string("Two delimiters with no token between them.");
        }

        auto token = str.substr(start, end - start);
        token.erase(token.begin(), std::find_if(token.begin(), token.end(), [](unsigned char ch) {
            return !std::isspace(ch);
            }));
        token.erase(std::find_if(token.rbegin(), token.rend(), [](unsigned char ch) {
            return !std::isspace(ch);
            }).base(), token.end());

        if (m_widthField < token.length())
        {
            m_widthField = token.length();
        }

        return token;
    }


    void Utilities::setDelimiter(char newDelimiter) {
        m_delimiter = newDelimiter;
    }

    char Utilities::getDelimiter() {
        return m_delimiter;
    }

   
} 
