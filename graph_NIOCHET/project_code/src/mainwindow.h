#pragma once

#include <QMainWindow>
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QMessageBox>
#include "graph.h"
#include "mapviewer.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void runAlgorithm();
    void clearAll();

private:
    void setupUI();
    void displayPath(const std::vector<unsigned int>& path, double length, int visited);
    
    MapViewer* mapViewer;
    QComboBox* algorithmCombo;
    QLineEdit* startEdit;
    QLineEdit* endEdit;
    QPushButton* runButton;
    QPushButton* clearButton;
    QTextEdit* resultText;
    QLabel* statusLabel;
    Graph graph;
};