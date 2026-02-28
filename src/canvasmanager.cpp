#include "canvasmanager.h"
#include <QPainter>

CanvasManager::CanvasManager(QObject *parent)
    : QObject(parent)
    , currentIndex(-1)
{
}

CanvasManager::~CanvasManager()
{
}

int CanvasManager::createCanvas(const QString& name, const QSize& size)
{
    CanvasData canvas(name, size);
    canvases.append(canvas);
    
    int index = canvases.size() - 1;
    
    // 如果这是第一个画布，自动切换到它
    if (currentIndex == -1) {
        currentIndex = index;
    }
    
    emit canvasAdded(index);
    return index;
}

void CanvasManager::deleteCanvas(int index)
{
    if (index < 0 || index >= canvases.size()) {
        return;
    }
    
    canvases.removeAt(index);
    
    // 调整当前索引
    if (currentIndex == index) {
        currentIndex = -1;
        if (!canvases.isEmpty()) {
            currentIndex = qMin(index, canvases.size() - 1);
        }
    } else if (currentIndex > index) {
        currentIndex--;
    }
    
    emit canvasRemoved(index);
}

void CanvasManager::switchCanvas(int index)
{
    if (index < 0 || index >= canvases.size()) {
        return;
    }
    
    if (currentIndex != index) {
        currentIndex = index;
        emit canvasSwitched(index);
    }
}

CanvasData* CanvasManager::getCurrentCanvas()
{
    if (currentIndex < 0 || currentIndex >= canvases.size()) {
        return nullptr;
    }
    return &canvases[currentIndex];
}

const CanvasData* CanvasManager::getCurrentCanvas() const
{
    if (currentIndex < 0 || currentIndex >= canvases.size()) {
        return nullptr;
    }
    return &canvases[currentIndex];
}

CanvasData* CanvasManager::getCanvas(int index)
{
    if (index < 0 || index >= canvases.size()) {
        return nullptr;
    }
    return &canvases[index];
}

const CanvasData* CanvasManager::getCanvas(int index) const
{
    if (index < 0 || index >= canvases.size()) {
        return nullptr;
    }
    return &canvases[index];
}

QString CanvasManager::getCanvasName(int index) const
{
    if (index < 0 || index >= canvases.size()) {
        return QString();
    }
    return canvases[index].name;
}

void CanvasManager::setCanvasName(int index, const QString& name)
{
    if (index < 0 || index >= canvases.size()) {
        return;
    }
    canvases[index].name = name;
    emit canvasRenamed(index);
}

QStringList CanvasManager::getCanvasNames() const
{
    QStringList names;
    for (const CanvasData& canvas : canvases) {
        names.append(canvas.name);
    }
    return names;
}

QImage CanvasManager::exportCanvas(int index) const
{
    if (index < 0 || index >= canvases.size()) {
        return QImage();
    }
    
    const CanvasData& canvas = canvases[index];
    QImage image(canvas.size, QImage::Format_ARGB32);
    image.fill(Qt::transparent);
    
    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 绘制背景
    if (canvas.layerManager.hasBackgroundImage()) {
        QImage bgImage = canvas.layerManager.getBackgroundImage();
        QImage scaledImage = bgImage.scaled(canvas.size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QPoint pos((canvas.size.width() - scaledImage.width()) / 2, 
                   (canvas.size.height() - scaledImage.height()) / 2);
        painter.drawImage(pos, scaledImage);
    } else {
        painter.fillRect(image.rect(), canvas.layerManager.getBackgroundColor());
    }
    
    // 绘制笔画
    for (const auto& stroke : canvas.layerManager.getStrokes()) {
        stroke->draw(painter);
    }
    
    // 绘制图形
    for (const auto& shape : canvas.layerManager.getShapes()) {
        shape->draw(painter);
    }
    
    // 绘制矢量
    for (const auto& vector : canvas.layerManager.getVectors()) {
        vector->draw(painter);
    }
    
    painter.end();
    
    return image;
}

QImage CanvasManager::exportCurrentCanvas() const
{
    return exportCanvas(currentIndex);
}