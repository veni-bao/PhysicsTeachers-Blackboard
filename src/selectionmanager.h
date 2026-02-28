#ifndef SELECTIONMANAGER_H
#define SELECTIONMANAGER_H

#include <QRect>
#include <QImage>
#include <QPoint>

// 选择管理器
class SelectionManager
{
public:
    enum class SelectionMode {
        None,
        Selecting,
        Selected,
        Pasting
    };
    
    SelectionManager();
    ~SelectionManager();
    
    // 选择模式
    void setSelectionMode(SelectionMode mode);
    SelectionMode getSelectionMode() const;
    
    // 选择区域
    void setSelectionRect(const QRect& rect);
    QRect getSelectionRect() const;
    
    // 复制内容
    void setCopiedImage(const QImage& image);
    QImage getCopiedImage() const;
    bool hasCopiedImage() const;
    
    // 粘贴位置
    void setPastePosition(const QPoint& position);
    QPoint getPastePosition() const;
    
    // 清除选择
    void clearSelection();
    void clearCopiedImage();
    
    // 检查点是否在选择区域内
    bool isPointInSelection(const QPoint& point) const;
    
private:
    SelectionMode selectionMode;
    QRect selectionRect;
    QImage copiedImage;
    QPoint pastePosition;
};

#endif // SELECTIONMANAGER_H