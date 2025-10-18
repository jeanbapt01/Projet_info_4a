#pragma once
#include <limits>

class Vertex {
public:
    unsigned int id;
    double lon;
    double lat;
    double x;
    double y;

    double weight;
    int parent;

    Vertex();
    Vertex(unsigned int id_);
    Vertex(unsigned int id_, double lon_, double lat_);
    void reset();
};
