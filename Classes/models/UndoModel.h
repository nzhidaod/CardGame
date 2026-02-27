#ifndef __UNDO_MODEL_H__
#define __UNDO_MODEL_H__

#include "cocos2d.h"
#include <vector>

/**
 * @brief 操作类型枚举
 * @details 定义可撤销的操作类型
 */
enum class ActionType {
    STACK_TO_TRAY,      ///< 从备用牌堆到底牌区
    PLAYFIELD_TO_TRAY   ///< 从主牌区到底牌区
};

/**
 * @brief 撤销记录结构体
 * @details 存储单次操作的完整信息，用于撤销时恢复状态
 * @note 属于models层，运行时动态数据
 */
struct UndoRecord {
    ActionType actionType;          ///< 操作类型
    int cardId;                     ///< 操作的卡牌ID
    cocos2d::Vec2 fromPosition;     ///< 原始位置
    cocos2d::Vec2 toPosition;       ///< 目标位置
    int previousTrayCardId;         ///< 操作前的底牌ID（-1表示无）
};

/**
 * @brief 撤销数据模型类
 * @details 管理撤销记录栈，支持压入、弹出和清空操作
 * @note 属于models层，运行时动态数据
 * 由UndoManager持有和操作
 */
class UndoModel {
public:
    std::vector<UndoRecord> records;    ///< 撤销记录栈

    /**
     * @brief 压入一条撤销记录
     * @param record 撤销记录
     */
    void pushRecord(const UndoRecord& record);

    /**
     * @brief 弹出并返回栈顶记录
     * @return UndoRecord 栈顶的撤销记录
     * @note 调用前需确保canUndo()返回true
     */
    UndoRecord popRecord();

    /**
     * @brief 检查是否可以撤销
     * @return bool 是否存在可撤销的记录
     */
    bool canUndo() const { return !records.empty(); }

    /**
     * @brief 清空所有撤销记录
     */
    void clear() { records.clear(); }
};

#endif