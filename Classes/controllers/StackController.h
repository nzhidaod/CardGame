#ifndef __STACK_CONTROLLER_H__
#define __STACK_CONTROLLER_H__

#include "models/GameModel.h"
#include "managers/UndoManager.h"

// 前向声明
class GameView;

/**
 * @brief 备用牌堆控制器类
 * @details 处理备用牌堆的用户交互和业务逻辑
 * 包括点击备用牌堆翻出新牌到底牌区
 * @note 属于controllers层，协调Model和View
 * 处理用户操作，更新模型状态，调用视图动画
 */
class StackController {
public:
    /**
     * @brief 初始化控制器
     * @param model 游戏数据模型指针
     * @param undoManager 撤销管理器指针
     */
    void init(GameModel* model, UndoManager* undoManager);

    /**
     * @brief 处理备用牌堆点击事件
     * @param gameView 游戏视图指针，用于播放动画
     */
    void handleStackClick(GameView* gameView);

private:
    GameModel* _gameModel;          ///< 游戏数据模型指针
    UndoManager* _undoManager;      ///< 撤销管理器指针
};

#endif