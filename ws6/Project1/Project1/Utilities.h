// Utilities.h
#ifndef SENECA_UTILITIES_H
#define SENECA_UTILITIES_H

#include "Person.h"
#include <istream>

namespace seneca {
    Person* buildInstance(std::istream& in);
}

#endif
