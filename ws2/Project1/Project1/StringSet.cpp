#include "StringSet.h"
#include <fstream>     
#include <sstream>      
#include <string> 
#include <iostream>


namespace seneca {
    StringSet::StringSet() {}

    StringSet::StringSet(const char* _filename) : strings(nullptr), numStrings(0) {
        if (_filename)
        {
            std::ifstream readFile(_filename);
            std::string _temp;

            if (readFile)
            {
                while (getline(readFile, _temp, ' '))
                {
                    ++numStrings; 
                }

                strings = new std::string[numStrings];

                readFile.clear(); 
                readFile.seekg(0, std::ios::beg); 

                size_t i = 0; 
                while (getline(readFile, strings[i], ' ') && i < numStrings)
                {
                    ++i; 
                }
            }
        }
    }

    StringSet::StringSet(StringSet&& other) noexcept
        : strings(other.strings), numStrings(other.numStrings) {
        other.strings = nullptr;
        other.numStrings = 0;
    }

    StringSet& StringSet::operator=(StringSet&& other) noexcept {
        if (this != &other)
        {
            delete[] strings;

            strings = other.strings;
            numStrings = other.numStrings;

            other.strings = nullptr;
            other.numStrings = 0;
        }
        return *this;
    }


    StringSet::~StringSet() {
        delete[] strings;
    }

    StringSet::StringSet(const StringSet& other)
        : strings(new std::string[other.numStrings]), 
        numStrings(other.numStrings)           
    {
        for (size_t i = 0; i < numStrings; ++i)
        {
            strings[i] = other.strings[i];
        }
    }

    StringSet& StringSet::operator=(const StringSet& other) {
        if (this != &other)
        {
            clear(); 
            numStrings = other.numStrings;
            strings = new std::string[numStrings];
            for (size_t i = 0; i < numStrings; ++i)
            {
                strings[i] = other.strings[i];
            }
        }
        return *this;
    }

    size_t StringSet::size() const {
        return numStrings; 
    }

    std::string StringSet::operator[](size_t index) const {
        if (index >= numStrings) return "";
        return strings[index];
    }

    void StringSet::clear() {
        delete[] strings;
        strings = nullptr;
        numStrings = 0;
    }
}
