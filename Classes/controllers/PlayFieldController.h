#ifndef __PLAY_FIELD_CONTROLLER_H__
#define __PLAY_FIELD_CONTROLLER_H__

#include "models/GameModel.h"
#include "managers/UndoManager.h"

// 前向声明
class GameView;

/**
 * @brief 主牌区控制器类
 * @details 处理主牌区的用户交互和业务逻辑
 * 包括卡牌点击检测、匹配验证和执行匹配操作
 * @note 属于controllers层，协调Model和View
 * 处理用户操作，更新模型状态，调用视图动画
 */
class PlayFieldController {
public:
    /**
     * @brief 初始化控制器
     * @param model 游戏数据模型指针
     * @param undoManager 撤销管理器指针
     */
    void init(GameModel* model, UndoManager* undoManager);

    /**
     * @brief 处理主牌区卡牌点击事件
     * @param cardId 点击的卡牌ID
     * @param gameView 游戏视图指针，用于播放动画
     */
    void handleCardClick(int cardId, GameView* gameView);

private:
    GameModel* _gameModel;          ///< 游戏数据模型指针
    UndoManager* _undoManager;      ///< 撤销管理器指针

    /**
     * @brief 根据ID查找主牌区卡牌
     * @param cardId 卡牌ID
     * @return CardModel* 找到的卡牌指针，未找到返回nullptr
     */
    CardModel* findCardById(int cardId);

    /**
     * @brief 检查卡牌是否可以与当前底牌匹配
     * @param card 要检查的卡牌
     * @return bool 是否可以匹配
     */
    bool canMatch(CardModel* card);

    /**
     * @brief 执行匹配操作
     * @param card 要匹配的卡牌
     * @param gameView 游戏视图指针
     * @details 播放匹配动画，更新模型状态，刷新视图
     */
    void executeMatch(CardModel* card, GameView* gameView);
};

#endif