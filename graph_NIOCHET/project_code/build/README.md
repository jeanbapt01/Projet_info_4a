# Path Finder - Graph Algorithms

## Compilation
```bash
mkdir build
cd build
cmake ..
cmake --build . --target graph_console  # Version console
cmake --build . --target graph_qt       # Version graphique
#ou 
cmake --build . # Version console et graphique
```

## Utilisation
```bash
./bin/graph_console --start ID_DÉPART --end ID_ARRIVÉE --algorithm ALGO --file FICHIER # Version console
./bin/graph_qt      # Version graphique
```

## Algorithmes
```bash
BFS

Dijkstra

A*
```


### Fichier de configuration
Créez `.vscode/settings.json` si vous utilisez VS Code :
```json
{
    "cmake.buildDirectory": "${workspaceFolder}/build",
    "files.associations": {
        "*.h": "cpp"
    }
}
