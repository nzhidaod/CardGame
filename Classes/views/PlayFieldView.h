#ifndef __PLAY_FIELD_VIEW_H__
#define __PLAY_FIELD_VIEW_H__

#include "CardView.h"
#include <map>

/**
 * @brief 主牌区视图类
 * @details 负责主牌区所有卡牌的视觉呈现和点击事件处理
 * 管理卡牌视图的添加、移除和点击回调
 * @note 属于views层，只负责显示和接收输入
 * 通过回调函数通知Controller处理点击事件
 */
class PlayFieldView : public cocos2d::Node {
public:
    /**
     * @brief 创建主牌区视图
     * @return PlayFieldView* 创建的主牌区视图对象
     */
    static PlayFieldView* create();

    /**
     * @brief 初始化主牌区视图
     * @return bool 初始化是否成功
     */
    bool init() override;

    /**
     * @brief 初始化卡牌列表
     * @param cards 卡牌数据模型指针列表
     */
    void initCards(const std::vector<CardModel*>& cards);

    /**
     * @brief 获取指定ID的卡牌视图
     * @param cardId 卡牌ID
     * @return CardView* 卡牌视图指针，未找到返回nullptr
     */
    CardView* getCardView(int cardId);

    /**
     * @brief 移除指定ID的卡牌视图
     * @param cardId 卡牌ID
     */
    void removeCard(int cardId);

    /**
     * @brief 添加卡牌视图（用于撤销操作恢复卡牌）
     * @param cardId 卡牌ID
     * @param cardView 卡牌视图指针
     */
    void addCardView(int cardId, CardView* cardView);

    /**
     * @brief 设置卡牌点击回调函数
     * @param callback 点击回调函数，参数为卡牌ID
     */
    void setOnCardClickCallback(const std::function<void(int)>& callback);

private:
    std::map<int, CardView*> _cardViews;        ///< 卡牌视图映射表
    std::function<void(int)> _onCardClickCallback;  ///< 卡牌点击回调函数
};

#endif