#include "undomanager.h"
#include <QDebug>

UndoManager::UndoManager()
    : maxSteps(10)
{
}

UndoManager::~UndoManager() = default;

bool UndoManager::canUndo() const
{
    return !undoStack.isEmpty();
}

void UndoManager::undo()
{
    if (!canUndo()) {
        qDebug() << "Cannot undo: undo stack is empty";
        return;
    }
    
    Operation operation = popFromUndoStack();
    pushToRedoStack(operation);
    
    qDebug() << "Undo operation:" << operation.description;
}

bool UndoManager::canRedo() const
{
    return !redoStack.isEmpty();
}

void UndoManager::redo()
{
    if (!canRedo()) {
        qDebug() << "Cannot redo: redo stack is empty";
        return;
    }
    
    Operation operation = popFromRedoStack();
    pushToUndoStack(operation);
    
    qDebug() << "Redo operation:" << operation.description;
}

void UndoManager::recordAddStroke(StrokePtr stroke)
{
    Operation operation;
    operation.type = OperationType::AddStroke;
    operation.objects.append(stroke);
    operation.description = "添加笔画";
    
    pushToUndoStack(operation);
    clearRedoStack();
}

void UndoManager::recordAddShape(ShapePtr shape)
{
    Operation operation;
    operation.type = OperationType::AddShape;
    operation.objects.append(shape);
    operation.description = "添加图形: " + shape->typeString();
    
    pushToUndoStack(operation);
    clearRedoStack();
}

void UndoManager::recordAddVector(VectorPtr vector)
{
    Operation operation;
    operation.type = OperationType::AddVector;
    operation.objects.append(vector);
    operation.description = "添加矢量";
    
    pushToUndoStack(operation);
    clearRedoStack();
}

void UndoManager::recordDeleteObjects(const QList<DrawablePtr>& objects)
{
    Operation operation;
    operation.type = OperationType::DeleteObject;
    operation.objects = objects;
    operation.description = QString("删除 %1 个对象").arg(objects.size());
    
    pushToUndoStack(operation);
    clearRedoStack();
}

void UndoManager::recordClearCanvas(const QList<DrawablePtr>& allObjects)
{
    Operation operation;
    operation.type = OperationType::ClearCanvas;
    operation.objects = allObjects;
    operation.description = "清空画布";
    
    pushToUndoStack(operation);
    clearRedoStack();
}

void UndoManager::recordModifyObject(DrawablePtr oldObject, DrawablePtr newObject)
{
    Operation operation;
    operation.type = OperationType::ModifyObject;
    operation.objects.append(oldObject);
    operation.deletedObjects.append(newObject);
    operation.description = "修改对象";
    
    pushToUndoStack(operation);
    clearRedoStack();
}

void UndoManager::clear()
{
    undoStack.clear();
    redoStack.clear();
    qDebug() << "Undo/Redo history cleared";
}

QString UndoManager::getUndoDescription() const
{
    if (!canUndo()) {
        return "无操作可撤销";
    }
    return undoStack.top().description;
}

QString UndoManager::getRedoDescription() const
{
    if (!canRedo()) {
        return "无操作可重做";
    }
    return redoStack.top().description;
}

int UndoManager::getUndoCount() const
{
    return undoStack.size();
}

int UndoManager::getRedoCount() const
{
    return redoStack.size();
}

void UndoManager::setMaxSteps(int steps)
{
    maxSteps = steps;
    
    // 如果当前栈超过新的最大步数，移除旧的操作
    while (undoStack.size() > maxSteps) {
        undoStack.remove(0);
    }
    while (redoStack.size() > maxSteps) {
        redoStack.remove(0);
    }
}

void UndoManager::clearRedoStack()
{
    redoStack.clear();
}

void UndoManager::pushToUndoStack(const Operation& operation)
{
    undoStack.push(operation);
    
    // 如果超过最大步数，移除最旧的操作
    while (undoStack.size() > maxSteps) {
        undoStack.remove(0);
    }
}

void UndoManager::pushToRedoStack(const Operation& operation)
{
    redoStack.push(operation);
    
    // 如果超过最大步数，移除最旧的操作
    while (redoStack.size() > maxSteps) {
        redoStack.remove(0);
    }
}

Operation UndoManager::popFromUndoStack()
{
    if (undoStack.isEmpty()) {
        return Operation();
    }
    return undoStack.pop();
}

Operation UndoManager::popFromRedoStack()
{
    if (redoStack.isEmpty()) {
        return Operation();
    }
    return redoStack.pop();
}