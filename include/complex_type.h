#pragma once
#include <string>
#include <iostream>

struct ComplexType {
    int id;
    std::string name;
    double value;

    bool operator==(const ComplexType& other) const;
};