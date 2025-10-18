#include "edge.h"

Edge::Edge() : to(0), w(0.0), name("") {}
Edge::Edge(unsigned int to_, double w_, const std::string &name_)
    : to(to_), w(w_), name(name_) {}
