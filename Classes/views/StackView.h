#ifndef __STACK_VIEW_H__
#define __STACK_VIEW_H__

#include "CardView.h"
#include <vector>

/**
 * @brief 备用牌堆视图类
 * @details 负责备用牌堆的视觉呈现和点击事件处理
 * 以堆叠效果显示卡牌，只响应顶部卡牌点击
 * @note 属于views层，只负责显示和接收输入
 * 通过回调函数通知Controller处理点击事件
 */
class StackView : public cocos2d::Node {
public:
    /**
     * @brief 创建备用牌堆视图
     * @return StackView* 创建的备用牌堆视图对象
     */
    static StackView* create();

    /**
     * @brief 初始化备用牌堆视图
     * @return bool 初始化是否成功
     */
    bool init() override;

    /**
     * @brief 初始化牌堆卡牌
     * @param cards 卡牌数据模型指针列表
     */
    void initStack(const std::vector<CardModel*>& cards);

    /**
     * @brief 获取顶部卡牌视图
     * @return CardView* 顶部卡牌视图指针，空堆返回nullptr
     */
    CardView* getTopCard();

    /**
     * @brief 弹出顶部卡牌视图
     */
    void popTopCard();

    /**
     * @brief 压入卡牌视图（用于撤销操作）
     * @param cardView 卡牌视图指针
     */
    void pushCard(CardView* cardView);

    /**
     * @brief 根据ID移除卡牌视图
     * @param cardId 卡牌ID
     */
    void removeCardById(int cardId);

    /**
     * @brief 设置点击回调函数
     * @param callback 点击回调函数
     */
    void setOnClickCallback(const std::function<void()>& callback);

private:
    std::vector<CardView*> _cardViews;      ///< 卡牌视图列表（堆叠顺序）
    std::function<void()> _onClickCallback; ///< 点击回调函数
};

#endif