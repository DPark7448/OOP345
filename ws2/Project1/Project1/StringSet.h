#ifndef SENECA_STRINGSET_H
#define SENECA_STRINGSET_H

#include <string>

namespace seneca {
    class StringSet {
    public:
        StringSet(); 
        explicit StringSet(const char* fileName); 
        ~StringSet(); 
        StringSet(const StringSet& other);
        StringSet& operator=(const StringSet& other); 
        size_t size() const; 
        std::string operator[](size_t index) const; 
        StringSet(StringSet&& other) noexcept;
        StringSet& operator=(StringSet&& other) noexcept;


    private:
        std::string* strings = nullptr;
        size_t numStrings = 0;

        void clear(); 
    };
}

#endif // SENECA_STRINGSET_H
