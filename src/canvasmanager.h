#ifndef CANVASMANAGER_H
#define CANVASMANAGER_H

#include <QObject>
#include <QList>
#include <QImage>
#include <QSize>
#include "layermanager.h"
#include "selectionmanager.h"

// 单个画布数据
struct CanvasData {
    QString name;
    QSize size;
    LayerManager layerManager;
    SelectionManager selectionManager;
    
    CanvasData() : size(1000, 700) {}
    CanvasData(const QString& n, const QSize& s) : name(n), size(s) {}
};

// 画布管理器
class CanvasManager : public QObject
{
    Q_OBJECT

public:
    CanvasManager(QObject *parent = nullptr);
    ~CanvasManager();
    
    // 画布管理
    int createCanvas(const QString& name, const QSize& size = QSize(1000, 700));
    void deleteCanvas(int index);
    void switchCanvas(int index);
    int getCurrentCanvasIndex() const { return currentIndex; }
    int getCanvasCount() const { return canvases.size(); }
    
    // 获取当前画布
    CanvasData* getCurrentCanvas();
    const CanvasData* getCurrentCanvas() const;
    
    // 获取指定画布
    CanvasData* getCanvas(int index);
    const CanvasData* getCanvas(int index) const;
    
    // 获取画布名称
    QString getCanvasName(int index) const;
    void setCanvasName(int index, const QString& name);
    
    // 获取画布列表
    QStringList getCanvasNames() const;
    
    // 导出画布为图片
    QImage exportCanvas(int index) const;
    QImage exportCurrentCanvas() const;

signals:
    void canvasAdded(int index);
    void canvasRemoved(int index);
    void canvasSwitched(int index);
    void canvasRenamed(int index);

private:
    QList<CanvasData> canvases;
    int currentIndex;
};

#endif // CANVASMANAGER_H