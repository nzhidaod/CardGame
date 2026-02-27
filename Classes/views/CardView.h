#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
#include "models/CardModel.h"
#include <functional>

// 卡牌尺寸常量
const float kCardWidth = 140.0f;    ///< 卡牌宽度（像素）
const float kCardHeight = 190.0f;   ///< 卡牌高度（像素）

/**
 * @brief 卡牌视图类
 * @details 负责单张卡牌的视觉呈现和点击事件处理
 * 包含卡牌背景、花色图标和点数数字的渲染
 * @note 属于views层，只负责显示和接收输入
 * 通过回调函数通知Controller处理点击事件
 */
class CardView : public cocos2d::Node {
public:
    /**
     * @brief 创建卡牌视图
     * @param model 卡牌数据模型指针
     * @return CardView* 创建的卡牌视图对象，失败返回nullptr
     */
    static CardView* create(CardModel* model);

    /**
     * @brief 初始化卡牌视图
     * @param model 卡牌数据模型指针
     * @return bool 初始化是否成功
     */
    bool init(CardModel* model);

    /**
     * @brief 更新显示状态
     * @details 根据模型状态更新可见性和位置
     */
    void updateDisplay();

    /**
     * @brief 移动到指定位置
     * @param targetPos 目标位置
     * @param duration 动画持续时间（秒）
     * @param callback 动画完成回调
     */
    void moveTo(const cocos2d::Vec2& targetPos, float duration,
        const std::function<void()>& callback);

    /**
     * @brief 设置点击回调函数
     * @param callback 点击回调函数，参数为卡牌ID
     */
    void setOnClickCallback(const std::function<void(int)>& callback);

    /**
     * @brief 获取卡牌数据模型
     * @return CardModel* 卡牌数据模型指针
     */
    CardModel* getCardModel() const { return _cardModel; }

private:
    /**
     * @brief 触摸结束事件处理
     * @param touch 触摸对象
     * @param event 事件对象
     */
    void onTouchEnded(cocos2d::Touch* touch, cocos2d::Event* event);

    /**
     * @brief 获取点数图片文件名
     * @param face 点数类型
     * @param isRed 是否为红色花色
     * @return std::string 图片文件路径
     */
    std::string getFaceImageName(CardFaceType face, bool isRed);

    /**
     * @brief 获取花色图片文件名
     * @param suit 花色类型
     * @return std::string 图片文件路径
     */
    std::string getSuitImageName(CardSuitType suit);

    CardModel* _cardModel;                  ///< 卡牌数据模型指针
    cocos2d::Sprite* _background;           ///< 背景精灵
    cocos2d::Sprite* _suitSprite;           ///< 花色精灵
    cocos2d::Sprite* _faceSprite;           ///< 点数精灵
    std::function<void(int)> _onClickCallback;  ///< 点击回调函数
};

#endif