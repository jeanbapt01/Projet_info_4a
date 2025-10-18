#include "mainwindow.h"
#include <QTimer>
#include <chrono>
#include "commify.h"

MainWindow::MainWindow(QWidget *parent) 
    : QMainWindow(parent) {
    
    // Charger le graphe
    if (!graph.load_from_file("../data/graph_dc_area.2022-03-11.txt")) {
        QMessageBox::critical(this, "Erreur", "Impossible de charger le fichier de données!");
        return;
    }
    
    setupUI();
}

void MainWindow::setupUI() {
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    
    // === PANEL DE CONTRÔLE ===
    QHBoxLayout* controlLayout = new QHBoxLayout();
    
    // Champs de saisie
    QLabel* startLabel = new QLabel("Départ ID:");
    startEdit = new QLineEdit();
    startEdit->setPlaceholderText("ex: 73964");
    startEdit->setMaximumWidth(100);
    
    QLabel* endLabel = new QLabel("Arrivée ID:");
    endEdit = new QLineEdit();
    endEdit->setPlaceholderText("ex: 272851");
    endEdit->setMaximumWidth(100);
    
    // Liste des algorithmes
    QLabel* algoLabel = new QLabel("Algorithme:");
    algorithmCombo = new QComboBox();
    algorithmCombo->addItem("BFS");
    algorithmCombo->addItem("Dijkstra");
    algorithmCombo->addItem("A*");
    
    // Boutons
    runButton = new QPushButton("Lancer l'algorithme");
    clearButton = new QPushButton("Effacer");
    
    // Ajout au layout
    controlLayout->addWidget(startLabel);
    controlLayout->addWidget(startEdit);
    controlLayout->addWidget(endLabel);
    controlLayout->addWidget(endEdit);
    controlLayout->addWidget(algoLabel);
    controlLayout->addWidget(algorithmCombo);
    controlLayout->addWidget(runButton);
    controlLayout->addWidget(clearButton);
    controlLayout->addStretch();
    
    // === ZONE RÉSULTATS ===
    QLabel* resultLabel = new QLabel("Résultats:");
    resultText = new QTextEdit();
    resultText->setReadOnly(true);
    resultText->setMaximumHeight(150);
    resultText->setPlaceholderText("Les résultats du calcul s'afficheront ici...");
    
    // === STATUT ===
    statusLabel = new QLabel("✅ Prêt - Entrez les IDs de départ et d'arrivée");
    
    // === CARTE ===
    QLabel* mapLabel = new QLabel("Carte:");
    mapViewer = new MapViewer();
    mapViewer->setGraph(&graph);
    
    // === ASSEMBLAGE FINAL ===
    mainLayout->addLayout(controlLayout);
    mainLayout->addWidget(statusLabel);
    mainLayout->addWidget(resultLabel);
    mainLayout->addWidget(resultText);
    mainLayout->addWidget(mapLabel);
    mainLayout->addWidget(mapViewer);
    
    // Connexions
    connect(runButton, &QPushButton::clicked, this, &MainWindow::runAlgorithm);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearAll);
    
    setWindowTitle("Path Finder - Graph Algorithms");
    resize(1400, 900);
}
void MainWindow::runAlgorithm() {
    // Vérifier les entrées
    if (startEdit->text().isEmpty() || endEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Saisie manquante", 
                           "Veuillez entrer les IDs de départ et d'arrivée!");
        return;
    }
    
    bool ok1, ok2;
    unsigned int start = startEdit->text().toUInt(&ok1);
    unsigned int end = endEdit->text().toUInt(&ok2);
    
    if (!ok1 || !ok2) {
        QMessageBox::warning(this, "Saisie invalide", 
                           "Les IDs doivent être des nombres valides!");
        return;
    }
    
    // Vérifier que les sommets existent
    if (graph.num_vertices() == 0) {
        QMessageBox::critical(this, "Erreur", "Le graphe n'est pas chargé!");
        return;
    }
    
    QString algorithm = algorithmCombo->currentText();
    statusLabel->setText("🔄 Calcul en cours...");
    resultText->clear();
    
    // Forcer l'actualisation de l'interface
    repaint();
    QApplication::processEvents();
    
    // Mesurer le temps
    auto start_time = std::chrono::high_resolution_clock::now();
    
    // Calculer le chemin
    std::vector<unsigned int> path;
    double length = 0.0;
    std::pair<bool, int> result;
    
    if (algorithm == "BFS") {
        result = graph.bfs(start, end, path, length);
    } else if (algorithm == "Dijkstra") {
        result = graph.dijkstra(start, end, path, length);
    } else { // A*
        result = graph.astar(start, end, path, length);
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
    
    // Afficher les ensembles d'exploration IMMÉDIATEMENT
    mapViewer->setAlgorithmState(graph.getLastOpenSet(), graph.getLastClosedSet());
    
    // Forcer l'affichage des ensembles
    repaint();
    QApplication::processEvents();
    
    // Petit délai pour voir l'exploration avant le chemin (optionnel)
    QTimer::singleShot(100, [this, path, result, length, duration]() {
        if (result.first) {
            statusLabel->setText(QString("✅ Chemin trouvé! %1 sommets, %2 mètres").arg(path.size()).arg(length, 0, 'f', 2));
            displayPath(path, length, result.second);
            mapViewer->setPath(path);
            resultText->append(QString("INFO: chemin calculé en %1 μs\n").arg(Commify(duration.count()).str()));
        } else {
            statusLabel->setText("❌ Aucun chemin trouvé");
            resultText->setPlainText("Aucun chemin trouvé entre les sommets sélectionnés.\n"
                                   "Vérifiez que les IDs existent dans le graphe.");
            mapViewer->clearSelection();
        }
    });
}
void MainWindow::displayPath(const std::vector<unsigned int>& path, double length, int visited) {
    resultText->clear();
    
    QString result;
    result += QString("==========================\n");
    result += QString("Chemin trouvé!\n");
    result += QString("Sommets visités: %1\n").arg(visited);
    result += QString("Sommets dans le chemin: %1\n").arg(path.size());
    result += QString("Longueur totale: %1 mètres\n").arg(length, 0, 'f', 2);
    result += QString("--------------------------\n");
    
    double cumulative = 0.0;
    for (size_t i = 0; i < path.size(); ++i) {
        if (i == 0) {
            result += QString("Sommet[%1] = %2, longueur = 0.00\n")
                     .arg(i + 1, 3).arg(path[i], 6);
        } else {
            double segment = graph.edge_weight(path[i-1], path[i]);
            cumulative += segment;
            result += QString("Sommet[%1] = %2, longueur = %3\n")
                     .arg(i + 1, 3).arg(path[i], 6).arg(cumulative, 8, 'f', 2);
        }
    }
    
    resultText->setPlainText(result);
}

void MainWindow::clearAll() {
    startEdit->clear();
    endEdit->clear();
    resultText->clear();
    mapViewer->clearSelection();
    statusLabel->setText("✅ Prêt - Entrez les IDs de départ et d'arrivée");
}