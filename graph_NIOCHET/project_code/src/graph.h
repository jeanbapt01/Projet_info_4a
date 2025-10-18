#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <unordered_set>
#include "vertex.h"
#include "edge.h"
#define _USE_MATH_DEFINES
#include <cmath>

class Graph {
public:
    explicit Graph(const std::string &filename);
    Graph();

    bool load_from_file(const std::string &filename);

    std::pair<bool, int> bfs(unsigned int start, unsigned int goal,
                             std::vector<unsigned int> &out_path, double &out_length);
    std::pair<bool, int> dijkstra(unsigned int start, unsigned int goal,
                                  std::vector<unsigned int> &out_path, double &out_length);
    std::pair<bool, int> astar(unsigned int start, unsigned int goal,
                               std::vector<unsigned int> &out_path, double &out_length);

    double edge_weight(unsigned int a, unsigned int b) const;
    size_t num_vertices() const;
    size_t num_edges() const;
    
    const std::unordered_set<unsigned int>& getLastOpenSet() const { return lastOpenSet; }
    const std::unordered_set<unsigned int>& getLastClosedSet() const { return lastClosedSet; }
    const std::unordered_map<unsigned int, Vertex>& getVertices() const { return verts; }
    const std::unordered_map<unsigned int, std::vector<Edge>>& getAdjacencyList() const { return adj; }

private:
    std::unordered_map<unsigned int, Vertex> verts;
    std::unordered_map<unsigned int, std::vector<Edge>> adj;
    
    // Pour la visualisation des algorithmes
    std::unordered_set<unsigned int> lastOpenSet;
    std::unordered_set<unsigned int> lastClosedSet;

    void clear_runtime();
    static std::pair<double, double> proj_mercator(double lon_deg, double lat_deg);
};