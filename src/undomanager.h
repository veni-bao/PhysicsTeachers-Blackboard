#ifndef UNDOMANAGER_H
#define UNDOMANAGER_H

#include <QStack>
#include <QImage>
#include "shapes.h"

// 操作类型枚举
enum class OperationType {
    AddStroke,
    AddShape,
    AddVector,
    DeleteObject,
    ClearCanvas,
    ModifyObject
};

// 操作记录
struct Operation {
    OperationType type;
    QList<DrawablePtr> objects;      // 操作涉及的对象
    QList<DrawablePtr> deletedObjects; // 被删除的对象（用于重做）
    QImage canvasSnapshot;          // 画布快照
    QString description;           // 操作描述
};

// 撤销/重做管理器
class UndoManager
{
public:
    UndoManager();
    ~UndoManager();
    
    // 撤销操作
    bool canUndo() const;
    void undo();
    
    // 重做操作
    bool canRedo() const;
    void redo();
    
    // 记录操作
    void recordAddStroke(StrokePtr stroke);
    void recordAddShape(ShapePtr shape);
    void recordAddVector(VectorPtr vector);
    void recordDeleteObjects(const QList<DrawablePtr>& objects);
    void recordClearCanvas(const QList<DrawablePtr>& allObjects);
    void recordModifyObject(DrawablePtr oldObject, DrawablePtr newObject);
    
    // 清空历史
    void clear();
    
    // 获取历史信息
    QString getUndoDescription() const;
    QString getRedoDescription() const;
    int getUndoCount() const;
    int getRedoCount() const;
    
    // 设置最大步数
    void setMaxSteps(int maxSteps);
    int getMaxSteps() const { return maxSteps; }
    
    // 获取撤销/重做栈（用于LayerManager执行操作）
    const QStack<Operation>& getUndoStack() const { return undoStack; }
    const QStack<Operation>& getRedoStack() const { return redoStack; }
    
    // 清空重做栈（当有新操作时）
    void clearRedoStack();
    
private:
    QStack<Operation> undoStack;
    QStack<Operation> redoStack;
    int maxSteps;
    
    // 辅助方法
    void pushToUndoStack(const Operation& operation);
    void pushToRedoStack(const Operation& operation);
    Operation popFromUndoStack();
    Operation popFromRedoStack();
};

#endif // UNDOMANAGER_H