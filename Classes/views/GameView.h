#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"
#include "PlayFieldView.h"
#include "StackView.h"
#include "CardView.h"

/**
 * @brief 游戏主视图类
 * @details 负责游戏整体界面的视觉呈现
 * 包含主牌区、备用牌堆、底牌区和撤销按钮的初始化和管理
 * @note 属于views层，只负责显示和接收输入
 * 提供动画播放接口供Controller调用
 */
class GameView : public cocos2d::Layer {
public:
    /**
     * @brief 创建游戏主视图
     * @return GameView* 创建的游戏视图对象
     */
    static GameView* create();

    /**
     * @brief 初始化游戏视图
     * @return bool 初始化是否成功
     */
    bool init() override;

    /**
     * @brief 初始化主牌区视图
     * @param view 主牌区视图指针
     */
    void initPlayField(PlayFieldView* view);

    /**
     * @brief 初始化备用牌堆视图
     * @param view 备用牌堆视图指针
     */
    void initStack(StackView* view);

    /**
     * @brief 初始化底牌
     * @param card 底牌视图指针
     */
    void initTrayCard(CardView* card);

    /**
     * @brief 获取主牌区视图
     * @return PlayFieldView* 主牌区视图指针
     */
    PlayFieldView* getPlayFieldView() { return _playFieldView; }

    /**
     * @brief 获取备用牌堆视图
     * @return StackView* 备用牌堆视图指针
     */
    StackView* getStackView() { return _stackView; }

    /**
     * @brief 获取底牌视图
     * @return CardView* 底牌视图指针
     */
    CardView* getTrayCardView() { return _trayCardView; }

    /**
     * @brief 更新底牌显示
     * @param newCard 新的底牌视图指针
     */
    void updateTrayCard(CardView* newCard);

    /**
     * @brief 清空底牌显示
     */
    void clearTrayCard();

    /**
     * @brief 播放匹配动画
     * @param cardId 移动的卡牌ID
     * @param fromPos 起始位置（世界坐标）
     * @param onComplete 动画完成回调
     */
    void playMatchAnimation(int cardId, const cocos2d::Vec2& fromPos,
        const std::function<void()>& onComplete);

    /**
     * @brief 创建撤销按钮
     * @param callback 点击回调函数
     */
    void createUndoButton(const std::function<void()>& callback);

private:
    PlayFieldView* _playFieldView;  ///< 主牌区视图
    StackView* _stackView;          ///< 备用牌堆视图
    CardView* _trayCardView;        ///< 底牌视图
};

#endif