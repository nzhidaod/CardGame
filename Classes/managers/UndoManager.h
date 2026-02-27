#ifndef __UNDO_MANAGER_H__
#define __UNDO_MANAGER_H__

#include "cocos2d.h"
#include "models/UndoModel.h"
#include "models/GameModel.h"

// 前向声明
class GameView;

/**
 * @brief 撤销管理器类
 * @details 处理游戏操作的撤销功能
 * 记录玩家操作并在撤销时恢复游戏状态
 * @note 属于managers层，作为Controller的成员变量
 * 持有UndoModel数据，禁止单例模式
 * 通过回调与View交互，禁止反向依赖Controller
 */
class UndoManager {
public:
    /**
     * @brief 初始化管理器
     * @param model 游戏数据模型指针
     */
    void init(GameModel* model);

    /**
     * @brief 记录从备用牌堆到底牌区的操作
     * @param card 移动的卡牌
     * @param prevTray 操作前的底牌
     */
    void recordStackToTray(CardModel* card, CardModel* prevTray);

    /**
     * @brief 记录从主牌区到底牌区的操作（使用卡牌原始位置）
     * @param card 移动的卡牌
     * @param prevTray 操作前的底牌
     */
    void recordPlayfieldToTray(CardModel* card, CardModel* prevTray);

    /**
     * @brief 记录从主牌区到底牌区的操作（指定原始位置）
     * @param card 移动的卡牌
     * @param prevTray 操作前的底牌
     * @param fromPos 原始位置坐标
     */
    void recordPlayfieldToTray(CardModel* card, CardModel* prevTray, const cocos2d::Vec2& fromPos);

    /**
     * @brief 执行撤销操作
     * @param gameView 游戏视图指针，用于播放撤销动画
     */
    void undo(GameView* gameView);

    /**
     * @brief 检查是否可以撤销
     * @return bool 是否存在可撤销的记录
     */
    bool canUndo() const { return _undoModel.canUndo(); }

private:
    UndoModel _undoModel;       ///< 撤销数据模型
    GameModel* _gameModel;      ///< 游戏数据模型指针

    /**
     * @brief 播放撤销动画
     * @param record 撤销记录
     * @param gameView 游戏视图指针
     */
    void animateUndo(const UndoRecord& record, GameView* gameView);

    /**
     * @brief 撤销动画完成后恢复状态
     * @param record 撤销记录
     * @param gameView 游戏视图指针
     */
    void restoreStateAfterUndo(const UndoRecord& record, GameView* gameView);

    /**
     * @brief 根据ID查找卡牌
     * @param cardId 卡牌ID
     * @return CardModel* 找到的卡牌指针，未找到返回nullptr
     */
    CardModel* findCardById(int cardId);
};

#endif