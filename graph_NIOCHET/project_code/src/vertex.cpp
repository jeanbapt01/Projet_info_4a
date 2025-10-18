#include "vertex.h"
#include <cmath>

Vertex::Vertex()
    : id(0), lon(0.0), lat(0.0), x(0.0), y(0.0),
      weight(std::numeric_limits<double>::infinity()), parent(-1) {}

Vertex::Vertex(unsigned int id_)
    : id(id_), lon(0.0), lat(0.0), x(0.0), y(0.0),
      weight(std::numeric_limits<double>::infinity()), parent(-1) {}

Vertex::Vertex(unsigned int id_, double lon_, double lat_)
    : id(id_), lon(lon_), lat(lat_), x(0.0), y(0.0),
      weight(std::numeric_limits<double>::infinity()), parent(-1) {}

void Vertex::reset() {
    weight = std::numeric_limits<double>::infinity();
    parent = -1;
}
