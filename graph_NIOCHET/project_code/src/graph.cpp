#define _USE_MATH_DEFINES
#include "graph.h"
#include <fstream>
#include <sstream>
#include <queue>
#include <cmath>
#include <iostream>
#include <limits>
#include <algorithm>
#include <unordered_set>

static constexpr double EARTH_RADIUS = 6371000.0;

Graph::Graph() {}

Graph::Graph(const std::string &filename) { 
    load_from_file(filename); 
}

void Graph::clear_runtime() {
    for (auto &p : verts)
        p.second.reset();
    
    lastOpenSet.clear();
    lastClosedSet.clear();
}

std::pair<double, double> Graph::proj_mercator(double lon_deg, double lat_deg) {
    // Définir le centre de la carte (Washington DC approximatif)
    static const double LON_CENTER = -77.0369;
    static const double LAT_CENTER = 38.9072;
    
    double lon_rad = lon_deg * M_PI / 180.0;
    double lat_rad = lat_deg * M_PI / 180.0;
    double lon_center_rad = LON_CENTER * M_PI / 180.0;
    double lat_center_rad = LAT_CENTER * M_PI / 180.0;
    
    // Projection Mercator locale
    double x = EARTH_RADIUS * cos(lat_center_rad) * (lon_rad - lon_center_rad);
    double y = EARTH_RADIUS * log(tan(M_PI/4.0 + lat_rad/2.0)) 
               - EARTH_RADIUS * log(tan(M_PI/4.0 + lat_center_rad/2.0));
    
    return {x, y};
}

bool Graph::load_from_file(const std::string &filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: cannot open file " << filename << std::endl;
        return false;
    }

    verts.clear();
    adj.clear();
    lastOpenSet.clear();
    lastClosedSet.clear();

    std::string line;
    size_t vcount = 0, ecount = 0;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string type;
        std::getline(ss, type, ',');

        // ----------- Vertex ----------
        if (type == "V" || type == "v") {
            std::string id_s, lon_s, lat_s;
            std::getline(ss, id_s, ',');
            std::getline(ss, lon_s, ',');
            std::getline(ss, lat_s, ',');

            if (id_s.empty() || lon_s.empty() || lat_s.empty())
                continue;

            unsigned int id = std::stoul(id_s);
            double lon = std::stod(lon_s);
            double lat = std::stod(lat_s);

            Vertex v(id, lon, lat);
            auto xy = proj_mercator(lon, lat);
            v.x = xy.first;
            v.y = xy.second;

            verts[id] = v;
            adj[id]; // créer une liste vide pour ce sommet
            vcount++;
        }

        // ----------- Edge ----------
        else if (type == "E" || type == "e") {
            std::string src_s, dst_s, len_s, name;
            std::getline(ss, src_s, ',');
            std::getline(ss, dst_s, ',');
            std::getline(ss, len_s, ',');
            std::getline(ss, name, ','); // lire le nom de la rue

            if (src_s.empty() || dst_s.empty()) continue;

            unsigned int src = std::stoul(src_s);
            unsigned int dst = std::stoul(dst_s);
            double w = 0.0;
            if (!len_s.empty()) w = std::stod(len_s);

            // Si longueur manquante, calculer distance
            if (w == 0.0 && verts.count(src) && verts.count(dst)) {
                double dx = verts[src].x - verts[dst].x;
                double dy = verts[src].y - verts[dst].y;
                w = std::sqrt(dx * dx + dy * dy);
            }

            // Graphe orienté - seulement dans un sens
            adj[src].push_back(Edge(dst, w, name));
            ecount++;
        }
    }

    std::cout << "Loaded " << vcount << " vertices and " << ecount << " edges." << std::endl;
    return true;
}

double Graph::edge_weight(unsigned int a, unsigned int b) const {
    auto it = adj.find(a);
    if (it == adj.end()) return 1e9;
    for (const auto &e : it->second)
        if (e.to == b) return e.w;
    return 1e9;
}

size_t Graph::num_vertices() const { 
    return verts.size(); 
}

size_t Graph::num_edges() const {
    size_t c = 0;
    for (auto &p : adj) c += p.second.size();
    return c;
}

// BFS avec visualisation
std::pair<bool, int> Graph::bfs(unsigned int start, unsigned int goal,
                                std::vector<unsigned int> &out_path, double &out_length) {
    clear_runtime();
    std::deque<unsigned int> q;
    std::unordered_set<unsigned int> visited;
    std::unordered_set<unsigned int> openSet;
    
    visited.insert(start);
    q.push_back(start);
    openSet.insert(start);
    verts[start].parent = -1;
    
    int visit_count = 0;
    bool found = false;

    while (!q.empty()) {
        unsigned int cur = q.front(); 
        q.pop_front();
        openSet.erase(cur);
        visit_count++;
        
        if (cur == goal) { 
            found = true; 
            break; 
        }
        
        lastClosedSet.insert(cur);
        
        for (auto &e : adj[cur]) {
            if (!visited.count(e.to)) {
                visited.insert(e.to);
                verts[e.to].parent = cur;
                q.push_back(e.to);
                openSet.insert(e.to);
            }
        }
        
        // Mettre à jour pour visualisation
        lastOpenSet = openSet;
    }

    if (!found) return {false, visit_count};
    
    out_path.clear();
    out_length = 0.0;
    int cur = goal;
    while (cur != -1) {
        out_path.push_back(cur);
        cur = verts[cur].parent;
    }
    std::reverse(out_path.begin(), out_path.end());
    
    // Calculer la longueur totale
    for (size_t i = 1; i < out_path.size(); ++i)
        out_length += edge_weight(out_path[i - 1], out_path[i]);
        
    return {true, visit_count};
}

// Dijkstra avec visualisation
std::pair<bool, int> Graph::dijkstra(unsigned int start, unsigned int goal,
                                     std::vector<unsigned int> &out_path, double &out_length) {
    clear_runtime();
    struct Node { 
        double d; 
        unsigned int id; 
    };
    
    auto cmp = [](const Node &a, const Node &b) { 
        return a.d > b.d; 
    };
    
    std::priority_queue<Node, std::vector<Node>, decltype(cmp)> pq(cmp);
    std::unordered_set<unsigned int> openSet;

    verts[start].weight = 0.0;
    pq.push({0.0, start});
    openSet.insert(start);
    lastOpenSet = openSet;
    
    int visited = 0;
    bool found = false;

    while (!pq.empty()) {
        Node n = pq.top(); 
        pq.pop();
        
        if (n.d != verts[n.id].weight) continue;
        
        openSet.erase(n.id);
        visited++;
        lastClosedSet.insert(n.id);
        
        if (n.id == goal) { 
            found = true; 
            break; 
        }
        
        for (auto &e : adj[n.id]) {
            double nd = n.d + e.w;
            if (nd < verts[e.to].weight) {
                verts[e.to].weight = nd;
                verts[e.to].parent = n.id;
                pq.push({nd, e.to});
                openSet.insert(e.to);
            }
        }
        
        // Mettre à jour pour visualisation
        lastOpenSet = openSet;
    }

    if (!found) return {false, visited};
    
    out_path.clear();
    out_length = verts[goal].weight;
    for (int cur = goal; cur != -1; cur = verts[cur].parent)
        out_path.push_back(cur);
    std::reverse(out_path.begin(), out_path.end());
    return {true, visited};
}

// A* avec visualisation
std::pair<bool, int> Graph::astar(unsigned int start, unsigned int goal,
                                  std::vector<unsigned int> &out_path, double &out_length) {
    clear_runtime();
    
    auto heuristic = [&](unsigned int a, unsigned int b) {
        auto &va = verts[a];
        auto &vb = verts[b];
        double dx = va.x - vb.x, dy = va.y - vb.y;
        return sqrt(dx * dx + dy * dy);
    };

    struct Node { 
        double f, g; 
        unsigned int id; 
    };
    
    auto cmp = [](const Node &a, const Node &b) { 
        return a.f > b.f; 
    };
    
    std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);
    std::unordered_set<unsigned int> openSet;

    verts[start].weight = 0.0;
    open.push({heuristic(start, goal), 0.0, start});
    openSet.insert(start);
    lastOpenSet = openSet;
    
    int visited = 0;
    bool found = false;

    while (!open.empty()) {
        Node n = open.top(); 
        open.pop();
        openSet.erase(n.id);
        
        if (n.g > verts[n.id].weight) continue;
        
        visited++;
        lastClosedSet.insert(n.id);
        
        if (n.id == goal) { 
            found = true; 
            break; 
        }
        
        for (auto &e : adj[n.id]) {
            double g2 = verts[n.id].weight + e.w;
            if (g2 < verts[e.to].weight) {
                verts[e.to].weight = g2;
                verts[e.to].parent = n.id;
                double f2 = g2 + heuristic(e.to, goal);
                open.push({f2, g2, e.to});
                openSet.insert(e.to);
            }
        }
        
        // Mettre à jour pour visualisation
        lastOpenSet = openSet;
    }

    if (!found) return {false, visited};
    
    out_path.clear();
    out_length = verts[goal].weight;
    for (int cur = goal; cur != -1; cur = verts[cur].parent)
        out_path.push_back(cur);
    std::reverse(out_path.begin(), out_path.end());
    return {true, visited};
}
