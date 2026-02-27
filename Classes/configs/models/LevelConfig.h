#ifndef __LEVEL_CONFIG_H__
#define __LEVEL_CONFIG_H__

#include "cocos2d.h"
#include <vector>

/**
 * @brief 花色类型枚举
 * @details 定义扑克牌的四种花色：梅花、方块、红桃、黑桃
 * 用于卡牌配置和运行时数据模型
 */
enum CardSuitType {
    CST_NONE = -1,      ///< 无花色（默认值）
    CST_CLUBS,          ///< 梅花（♣）
    CST_DIAMONDS,       ///< 方块（♦）
    CST_HEARTS,         ///< 红桃（♥）
    CST_SPADES,         ///< 黑桃（♠）
    CST_NUM_CARD_SUIT_TYPES ///< 花色类型总数
};

/**
 * @brief 点数类型枚举
 * @details 定义扑克牌的13个点数，从A到K
 * 用于卡牌配置和运行时数据模型
 */
enum CardFaceType {
    CFT_NONE = -1,      ///< 无点数（默认值）
    CFT_ACE,            ///< A（1点）
    CFT_TWO,            ///< 2
    CFT_THREE,          ///< 3
    CFT_FOUR,           ///< 4
    CFT_FIVE,           ///< 5
    CFT_SIX,            ///< 6
    CFT_SEVEN,          ///< 7
    CFT_EIGHT,          ///< 8
    CFT_NINE,           ///< 9
    CFT_TEN,            ///< 10
    CFT_JACK,           ///< J（11点）
    CFT_QUEEN,          ///< Q（12点）
    CFT_KING,           ///< K（13点）
    CFT_NUM_CARD_FACE_TYPES ///< 点数类型总数
};

/**
 * @brief 单张卡牌配置结构体
 * @details 存储单张卡牌的静态配置信息，包括点数、花色和位置
 * 用于从JSON配置文件解析关卡数据
 * @note 属于configs层，存储静态配置数据
 */
struct CardConfig {
    int cardFace;               ///< 卡牌点数（对应CardFaceType枚举）
    int cardSuit;               ///< 卡牌花色（对应CardSuitType枚举）
    cocos2d::Vec2 position;     ///< 卡牌在屏幕上的位置坐标
};

/**
 * @brief 关卡配置类
 * @details 存储单个关卡的所有静态配置数据
 * 包含主牌区卡牌列表和备用牌堆卡牌列表
 * @note 属于configs层，由LevelConfigLoader从JSON文件加载
 * 通过GameModelFromLevelGenerator转换为GameModel运行时数据
 */
class LevelConfig {
public:
    std::vector<CardConfig> playfieldCards; ///< 主牌区卡牌配置列表
    std::vector<CardConfig> stackCards;     ///< 备用牌堆卡牌配置列表
};

#endif