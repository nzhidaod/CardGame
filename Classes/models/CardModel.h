#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include "configs/models/LevelConfig.h"

/**
 * @brief 卡牌数据模型类
 * @details 存储单张卡牌的运行时动态数据
 * 包含卡牌ID、点数、花色、状态（是否翻开、是否已匹配）和位置信息
 * @note 属于models层，运行时动态数据
 * 支持序列化/反序列化（用于游戏存档）
 */
class CardModel {
public:
    int cardId;                 ///< 卡牌唯一标识符
    CardFaceType face;          ///< 卡牌点数类型
    CardSuitType suit;          ///< 卡牌花色类型
    bool isFaceUp;              ///< 是否翻开（true=正面朝上）
    bool isMatched;             ///< 是否已匹配消除
    cocos2d::Vec2 position;     ///< 当前位置坐标

    /**
     * @brief 构造函数
     * @param id 卡牌唯一ID
     * @param f 点数类型
     * @param s 花色类型
     */
    CardModel(int id, CardFaceType f, CardSuitType s)
        : cardId(id), face(f), suit(s), isFaceUp(true),
        isMatched(false), position(cocos2d::Vec2::ZERO) {}

    /**
     * @brief 获取卡牌的数值（1-13）
     * @return int 卡牌数值，A=1, 2-10=对应数值, J=11, Q=12, K=13
     */
    int getFaceValue() const { return static_cast<int>(face) + 1; }

    /**
     * @brief 检查是否可以与另一张卡牌匹配
     * @param other 另一张卡牌模型
     * @return bool 是否可以匹配（点数相差1，循环匹配A和K）
     * @details 匹配规则：点数差为1或12（A和K循环匹配）
     * 无花色限制
     */
    bool canMatch(const CardModel& other) const;
};

#endif