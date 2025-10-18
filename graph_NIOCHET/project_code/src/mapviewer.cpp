#include "mapviewer.h"
#include <QGraphicsLineItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsPolygonItem>
#include <QColor>
#include <QApplication>
#include <QBrush>
#include <QPainter>
#include <QFont>
#include <QPolygonF>
#include <QGraphicsTextItem>
#include <QGraphicsItemGroup>
#include <QTransform>
#include <limits>

MapViewer::MapViewer(QWidget *parent) 
    : QGraphicsView(parent), graph(nullptr), cacheValid(false) {
    scene = new QGraphicsScene(this);
    
    // FOND NOIR pour contraste avec le jaune
    scene->setBackgroundBrush(QBrush(Qt::black));
    
    setScene(scene);
    setDragMode(QGraphicsView::ScrollHandDrag);
    
    // OPTIMISATIONS
    setRenderHint(QPainter::Antialiasing, true);
    setRenderHint(QPainter::SmoothPixmapTransform, true);
    setOptimizationFlags(QGraphicsView::DontSavePainterState);
    setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);
    setCacheMode(QGraphicsView::CacheBackground);
    
    // CRÉER UN GROUPE PARENT POUR TOUS LES ÉLÉMENTS
    algorithmGroup = new QGraphicsItemGroup();
    pathGroup = new QGraphicsItemGroup();
    scene->addItem(algorithmGroup);
    scene->addItem(pathGroup);
}

void MapViewer::drawBackground(QPainter* painter, const QRectF& rect) {
    // Dessiner le fond noir
    painter->fillRect(rect, Qt::black);
    
    // Si le cache est valide, dessiner la carte depuis le cache
    if (cacheValid && !baseMapCache.isNull()) {
        painter->drawPixmap(scene->sceneRect(), baseMapCache, baseMapCache.rect());
    }
}

void MapViewer::setGraph(Graph* g) {
    graph = g;
    // Créer le cache de la carte de base
    createBaseMapCache();
    
    // Ajuster la vue pour voir toute la carte au départ
    if (graph) {
        fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
    }
}

void MapViewer::createBaseMapCache() {
    if (!graph) return;
    
    const auto& vertices = graph->getVertices();
    if (vertices.empty()) return;
    
    // CALCULER LA TAILLE RÉELLE DE LA CARTE
    double minX = std::numeric_limits<double>::max();
    double maxX = std::numeric_limits<double>::lowest();
    double minY = std::numeric_limits<double>::max();
    double maxY = std::numeric_limits<double>::lowest();
    
    for (const auto& vertexPair : vertices) {
        const Vertex& v = vertexPair.second;
        minX = std::min(minX, v.x);
        maxX = std::max(maxX, v.x);
        minY = std::min(minY, -v.y);
        maxY = std::max(maxY, -v.y);
    }
    
    // Ajouter une marge
    double margin = 500;
    QRectF mapRect(minX - margin, minY - margin, 
                   (maxX - minX) + 2 * margin, 
                   (maxY - minY) + 2 * margin);
    
    // Définir la scène pour couvrir toute la carte
    scene->setSceneRect(mapRect);
    
    // Positionner les groupes dans la scène
    algorithmGroup->setPos(0, 0);
    pathGroup->setPos(0, 0);
    
    // Créer une pixmap pour le cache
    QSize cacheSize(2048, 2048);
    
    baseMapCache = QPixmap(cacheSize);
    baseMapCache.fill(Qt::transparent);
    
    QPainter cachePainter(&baseMapCache);
    cachePainter.setRenderHint(QPainter::Antialiasing, true);
    
    // Calculer la transformation pour adapter la carte au cache
    QTransform transform;
    transform.scale(cacheSize.width() / mapRect.width(), 
                    cacheSize.height() / mapRect.height());
    transform.translate(-mapRect.left(), -mapRect.top());
    cachePainter.setTransform(transform);
    
    const auto& adjacency = graph->getAdjacencyList();
    
    // Dessiner toutes les arêtes en GRIS CLAIR
    QPen roadPen(QColor(80, 80, 80), 8);
    for (const auto& vertexPair : vertices) {
        unsigned int id = vertexPair.first;
        const Vertex& v = vertexPair.second;
        
        auto it = adjacency.find(id);
        if (it != adjacency.end()) {
            for (const Edge& e : it->second) {
                auto targetIt = vertices.find(e.to);
                if (targetIt != vertices.end()) {
                    const Vertex& v2 = targetIt->second;
                    cachePainter.setPen(roadPen);
                    cachePainter.drawLine(QPointF(v.x, -v.y), QPointF(v2.x, -v2.y));
                }
            }
        }
    }
    
    // Dessiner les sommets en GRIS TRÈS CLAIR
    QPen vertexPen(QColor(120, 120, 120), 4);
    QBrush vertexBrush(QColor(120, 120, 120));
    for (const auto& vertexPair : vertices) {
        const Vertex& v = vertexPair.second;
        cachePainter.setPen(vertexPen);
        cachePainter.setBrush(vertexBrush);
        cachePainter.drawEllipse(QPointF(v.x, -v.y), 6, 6);
    }
    
    cachePainter.end();
    cacheValid = true;
    
    // Forcer le redessin
    viewport()->update();
}

void MapViewer::drawAlgorithmState(const std::unordered_set<unsigned int>& openSet, 
                                  const std::unordered_set<unsigned int>& closedSet) {
    if (!graph) return;
    
    // SUPPRIMER les anciens éléments d'algorithmes du groupe
    for (QGraphicsItem* item : algorithmGroup->childItems()) {
        algorithmGroup->removeFromGroup(item);
        delete item;
    }
    
    const auto& vertices = graph->getVertices();
    
    // 1. Dessiner les sommets visités (closed set) en ORANGE
    for (unsigned int id : closedSet) {
        if (vertices.count(id)) {
            const Vertex& v = vertices.at(id);
            QGraphicsEllipseItem* dot = new QGraphicsEllipseItem(v.x - 25, -v.y - 25, 50, 50);
            dot->setBrush(QBrush(QColor(255, 140, 0)));
            dot->setPen(QPen(Qt::white, 4));
            algorithmGroup->addToGroup(dot);
        }
    }
    
    // 2. Dessiner les sommets en cours d'exploration (open set) en BLEU
    for (unsigned int id : openSet) {
        if (vertices.count(id)) {
            const Vertex& v = vertices.at(id);
            QGraphicsEllipseItem* dot = new QGraphicsEllipseItem(v.x - 30, -v.y - 30, 60, 60);
            dot->setBrush(QBrush(QColor(0, 191, 255)));
            dot->setPen(QPen(Qt::white, 4));
            algorithmGroup->addToGroup(dot);
        }
    }
}

QGraphicsItem* MapViewer::createFlag(const QPointF& position, const QColor& color, const QString& text, bool isStart) {
    QGraphicsItemGroup* flagGroup = new QGraphicsItemGroup();
    
    // VALEURS POUR DRAPEAUX GÉANTS
    double poleHeight = 400;
    double poleThickness = 15;
    double flagWidth = 250;
    int textSize = 50;
    
    // Mât du drapeau
    QGraphicsLineItem* pole = new QGraphicsLineItem(0, 0, 0, -poleHeight);
    pole->setPen(QPen(Qt::white, poleThickness));
    pole->setPos(position);
    flagGroup->addToGroup(pole);
    
    // Drapeau (triangle)
    QPolygonF flagPolygon;
    if (isStart) {
        flagPolygon << QPointF(0, -poleHeight * 0.75) 
                    << QPointF(flagWidth, -poleHeight * 0.5) 
                    << QPointF(0, -poleHeight * 0.25);
    } else {
        flagPolygon << QPointF(0, -poleHeight * 0.75) 
                    << QPointF(-flagWidth, -poleHeight * 0.5) 
                    << QPointF(0, -poleHeight * 0.25);
    }
    
    QGraphicsPolygonItem* flag = new QGraphicsPolygonItem(flagPolygon);
    flag->setBrush(QBrush(color));
    flag->setPen(QPen(Qt::black, 4));
    flag->setPos(position);
    flagGroup->addToGroup(flag);
    
    // Texte
    QGraphicsTextItem* flagText = new QGraphicsTextItem(text);
    flagText->setDefaultTextColor(Qt::white);
    flagText->setFont(QFont("Arial", textSize, QFont::Bold));
    
    if (isStart) {
        flagText->setPos(position + QPointF(flagWidth + 10, -poleHeight * 0.55));
    } else {
        flagText->setPos(position + QPointF(-flagWidth - 120, -poleHeight * 0.55));
    }
    
    flagGroup->addToGroup(flagText);
    
    return flagGroup;
}

void MapViewer::drawPath(const std::vector<unsigned int>& path) {
    if (!graph || path.empty()) return;
    
    // SUPPRIMER l'ancien chemin du groupe
    for (QGraphicsItem* item : pathGroup->childItems()) {
        pathGroup->removeFromGroup(item);
        delete item;
    }
    
    const auto& vertices = graph->getVertices();
    
    // Dessiner le chemin en ROUGE TRÈS ÉPAIS
    for (size_t i = 1; i < path.size(); i++) {
        unsigned int from = path[i-1];
        unsigned int to = path[i];
        
        if (vertices.count(from) && vertices.count(to)) {
            const Vertex& v1 = vertices.at(from);
            const Vertex& v2 = vertices.at(to);
            
            QGraphicsLineItem* pathLine = new QGraphicsLineItem(v1.x, -v1.y, v2.x, -v2.y);
            pathLine->setPen(QPen(QColor(255, 0, 0), 80));
            pathGroup->addToGroup(pathLine);
        }
    }
    
    // DRAPEAUX
    if (vertices.count(path.front())) {
        const Vertex& start = vertices.at(path.front());
        QGraphicsItem* startFlag = createFlag(QPointF(start.x, -start.y), QColor(0, 255, 0), "START", true);
        pathGroup->addToGroup(startFlag);
    }
    
    if (vertices.count(path.back())) {
        const Vertex& end = vertices.at(path.back());
        QGraphicsItem* endFlag = createFlag(QPointF(end.x, -end.y), QColor(255, 255, 0), "END", false);
        pathGroup->addToGroup(endFlag);
    }
}

void MapViewer::setAlgorithmState(const std::unordered_set<unsigned int>& openSet, 
                                 const std::unordered_set<unsigned int>& closedSet) {
    currentOpenSet = openSet;
    currentClosedSet = closedSet;
    drawAlgorithmState(openSet, closedSet);
}

void MapViewer::setPath(const std::vector<unsigned int>& path) {
    currentPath = path;
    drawPath(path);
}

void MapViewer::clearSelection() {
    // SUPPRIMER tous les éléments des groupes
    for (QGraphicsItem* item : algorithmGroup->childItems()) {
        algorithmGroup->removeFromGroup(item);
        delete item;
    }
    
    for (QGraphicsItem* item : pathGroup->childItems()) {
        pathGroup->removeFromGroup(item);
        delete item;
    }
    
    currentPath.clear();
    currentOpenSet.clear();
    currentClosedSet.clear();
}

void MapViewer::wheelEvent(QWheelEvent* event) {
    double scaleFactor = 1.1;
    if (event->angleDelta().y() > 0) {
        scale(scaleFactor, scaleFactor);
    } else {
        scale(1.0 / scaleFactor, 1.0 / scaleFactor);
    }
    
    event->accept();
}

void MapViewer::showEvent(QShowEvent* event) {
    QGraphicsView::showEvent(event);
    if (graph) {
        fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
    }
}