#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include "CardModel.h"
#include <vector>

/**
 * @brief 游戏数据模型类
 * @details 存储游戏运行时的核心动态数据
 * 包含主牌区卡牌、备用牌堆、当前底牌等游戏状态
 * @note 属于models层，运行时动态数据
 * 支持序列化/反序列化（用于游戏存档和恢复）
 */
class GameModel {
public:
    std::vector<CardModel> playfieldCards;  ///< 主牌区卡牌列表
    std::vector<CardModel> stackCards;      ///< 备用牌堆卡牌列表
    CardModel* currentTrayCard;             ///< 当前底牌（手牌区顶部牌）

    /**
     * @brief 构造函数
     * @note 初始化时无当前底牌
     */
    GameModel() : currentTrayCard(nullptr) {}

    /**
     * @brief 获取主牌区中可操作的卡牌列表
     * @return std::vector<CardModel*> 可操作的卡牌指针列表
     * @details 返回已翻开且未匹配的卡牌
     */
    std::vector<CardModel*> getAvailablePlayfieldCards();

    /**
     * @brief 检查是否获胜
     * @return bool 主牌区所有卡牌是否都已匹配消除
     */
    bool isWin() const;
};

#endif