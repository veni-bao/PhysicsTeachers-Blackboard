#include "selectionmanager.h"

SelectionManager::SelectionManager()
    : selectionMode(SelectionMode::None)
{
}

SelectionManager::~SelectionManager()
{
}

void SelectionManager::setSelectionMode(SelectionMode mode)
{
    selectionMode = mode;
}

SelectionManager::SelectionMode SelectionManager::getSelectionMode() const
{
    return selectionMode;
}

void SelectionManager::setSelectionRect(const QRect& rect)
{
    selectionRect = rect.normalized();
}

QRect SelectionManager::getSelectionRect() const
{
    return selectionRect;
}

void SelectionManager::setCopiedImage(const QImage& image)
{
    copiedImage = image;
}

QImage SelectionManager::getCopiedImage() const
{
    return copiedImage;
}

bool SelectionManager::hasCopiedImage() const
{
    return !copiedImage.isNull();
}

void SelectionManager::setPastePosition(const QPoint& position)
{
    pastePosition = position;
}

QPoint SelectionManager::getPastePosition() const
{
    return pastePosition;
}

void SelectionManager::clearSelection()
{
    selectionRect = QRect();
    selectionMode = SelectionMode::None;
}

void SelectionManager::clearCopiedImage()
{
    copiedImage = QImage();
    pastePosition = QPoint();
}

bool SelectionManager::isPointInSelection(const QPoint& point) const
{
    return selectionRect.contains(point);
}