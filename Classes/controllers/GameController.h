#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/GameView.h"

class PlayFieldController;
class StackController;
class UndoManager;

/**
 * @brief 游戏主控制器类
 * @details 管理整个游戏流程，协调各子控制器和视图
 * 负责游戏初始化、关卡加载和资源管理
 * @note 属于controllers层，顶层控制器
 * 持有并管理GameModel、子控制器和GameView的生命周期
 */
class GameController {
public:
    /**
     * @brief 构造函数
     */
    GameController();

    /**
     * @brief 析构函数
     * @note 释放所有管理的资源
     */
    ~GameController();

    /**
     * @brief 开始游戏
     * @param levelId 关卡ID
     * @param parentNode 父节点，用于添加游戏视图
     */
    void startGame(int levelId, cocos2d::Node* parentNode);

    /**
     * @brief 获取游戏数据模型
     * @return GameModel* 游戏数据模型指针
     */
    GameModel* getGameModel() { return _gameModel; }

private:
    GameModel* _gameModel;                  ///< 游戏数据模型
    GameView* _gameView;                    ///< 游戏主视图
    PlayFieldController* _playFieldController;  ///< 主牌区控制器
    StackController* _stackController;      ///< 备用牌堆控制器
    UndoManager* _undoManager;              ///< 撤销管理器

    /**
     * @brief 初始化子控制器
     */
    void initControllers();

    /**
     * @brief 初始化视图
     * @param parentNode 父节点
     */
    void initViews(cocos2d::Node* parentNode);
};

#endif