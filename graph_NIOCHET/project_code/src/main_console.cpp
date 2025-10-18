// main.cpp - NOUVELLE VERSION
#include "graph.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include "commify.h"  // À créer

int main(int argc, char *argv[]) {
    // Vérifier les arguments selon le format demandé
    if (argc != 9) {
        std::cerr << "Usage: " << argv[0] 
                  << " --start <start_id> --end <end_id> --algorithm <alg> --file <graph_file>\n";
        std::cerr << "Algorithms: bfs, dijkstra, astar\n";
        return 1;
    }

    // Parser les arguments correctement
    std::string filename, alg;
    unsigned int start = 0, goal = 0;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--file" && i+1 < argc) {
            filename = argv[++i];
        }
        else if (arg == "--start" && i+1 < argc) {
            start = std::stoul(argv[++i]);
        }
        else if (arg == "--end" && i+1 < argc) {
            goal = std::stoul(argv[++i]);
        }
        else if (arg == "--algorithm" && i+1 < argc) {
            alg = argv[++i];
        }
    }

    // Vérifier que tous les paramètres sont présents
    if (filename.empty() || start == 0 || goal == 0 || alg.empty()) {
        std::cerr << "Error: Missing parameters!\n";
        return 1;
    }

    // Charger le graphe
    Graph graph;
    if (!graph.load_from_file(filename)) {
        return 1;
    }

    // Mesurer le temps
    auto start_time = std::chrono::high_resolution_clock::now();
    
    std::vector<unsigned int> path;
    double length = 0.0;
    std::pair<bool, int> res;
    int total_visited = 0;

    // Exécuter l'algorithme choisi
    if (alg == "bfs") {
        res = graph.bfs(start, goal, path, length);
        total_visited = res.second;
    }
    else if (alg == "dijkstra") {
        res = graph.dijkstra(start, goal, path, length);
        total_visited = res.second;
    }
    else if (alg == "astar") {
        res = graph.astar(start, goal, path, length);
        total_visited = res.second;
    }
    else {
        std::cerr << "Unknown algorithm: " << alg << "\n";
        return 1;
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);

    // Affichage des résultats
    if (!res.first) {
        std::cout << "No path found from " << start << " to " << goal << "\n";
        return 0;
    }

    // Dans main.cpp - remplacer la partie affichage par :
std::cout << "==========================\n";
std::cout << "Goal found\n";
std::cout << "Total Iteration = " << total_visited << "\n";
std::cout << "Total visited vertex = " << total_visited << "\n"; 
std::cout << "Total vertex on path from start to end = " << path.size() << "\n";

// Affichage du chemin avec formatage aligné
std::cout << std::fixed << std::setprecision(2);
double cumulative = 0.0;

for (size_t i = 0; i < path.size(); ++i) {
    if (i == 0) {
        std::cout << "Vertex[ " << std::setw(3) << i+1 << " ] : id = " 
                  << std::setw(6) << path[i] << ", length = 0.00\n";
    } else {
        double segment_length = graph.edge_weight(path[i-1], path[i]);
        cumulative += segment_length;
        std::cout << "Vertex[ " << std::setw(3) << i+1 << " ] : id = " 
                  << std::setw(6) << path[i] << ", length = " << cumulative << "\n";
    }
}

// Affichage du temps avec Commify
std::cout << "INFO: path computed in " << Commify(duration.count()) << "us\n";

    return 0;
}