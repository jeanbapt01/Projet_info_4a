#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QWheelEvent>
#include <QPainter>
#include <QFont>
#include <QList>
#include <QGraphicsItemGroup>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include "graph.h"

class MapViewer : public QGraphicsView {
    Q_OBJECT

public:
    MapViewer(QWidget *parent = nullptr);
    void setGraph(Graph* graph);
    void setPath(const std::vector<unsigned int>& path);
    void setAlgorithmState(const std::unordered_set<unsigned int>& openSet, 
                          const std::unordered_set<unsigned int>& closedSet);
    void clearSelection();

protected:
    void wheelEvent(QWheelEvent* event) override;
    void drawBackground(QPainter* painter, const QRectF& rect) override;
    void showEvent(QShowEvent* event) override;

private:
    QGraphicsScene* scene;
    Graph* graph;
    std::vector<unsigned int> currentPath;
    std::unordered_set<unsigned int> currentOpenSet;
    std::unordered_set<unsigned int> currentClosedSet;

    QGraphicsItemGroup* algorithmGroup;
    QGraphicsItemGroup* pathGroup;
    
    // CACHE pour les performances
    QPixmap baseMapCache;
    bool cacheValid;
    
    void createBaseMapCache();
    void drawAlgorithmState(const std::unordered_set<unsigned int>& openSet, 
                           const std::unordered_set<unsigned int>& closedSet);
    void drawPath(const std::vector<unsigned int>& path);
    QGraphicsItem* createFlag(const QPointF& position, const QColor& color, const QString& text, bool isStart);
};