#include "complex_type.h"

bool ComplexType::operator==(const ComplexType& other) const {
    return id == other.id && name == other.name && value == other.value;
}
