/**
 * @file UndoModel.cpp
 * @brief 撤销数据模型实现
 */

#include "UndoModel.h"

void UndoModel::pushRecord(const UndoRecord& record) {
    records.push_back(record);
}

UndoRecord UndoModel::popRecord() {
    UndoRecord record = records.back();
    records.pop_back();
    return record;
}