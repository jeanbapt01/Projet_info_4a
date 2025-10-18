#pragma once
#include <string>

class Edge {
public:
    unsigned int to;
    double w;
    std::string name;

    Edge();
    Edge(unsigned int to_, double w_, const std::string &name_ = "");
};
