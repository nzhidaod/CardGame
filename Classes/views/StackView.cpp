/**
 * @file StackView.cpp
 * @brief 备用牌堆视图实现
 */

#include "StackView.h"

USING_NS_CC;

StackView* StackView::create() {
    StackView* ret = new (std::nothrow) StackView();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool StackView::init() {
    if (!Node::init()) return false;
    this->setContentSize(Size(200, 300));

    // 添加半透明背景以便查看堆叠效果
    auto bg = LayerColor::create(Color4B(0, 0, 0, 100));
    bg->setContentSize(Size(200, 300));
    this->addChild(bg, -1);

    return true;
}

void StackView::initStack(const std::vector<CardModel*>& cards) {
    // 清理旧视图
    for (auto cardView : _cardViews) {
        _eventDispatcher->removeEventListenersForTarget(cardView);
        cardView->removeFromParent();
    }
    _cardViews.clear();

    // 创建新的卡牌视图（只显示未匹配的）
    int count = 0;
    for (auto model : cards) {
        if (model->isMatched) continue;

        auto cardView = CardView::create(model);

        // 堆叠效果：每张卡牌微偏移，形成堆叠视觉效果
        float offsetX = count * 3.0f;
        float offsetY = count * 3.0f;
        cardView->setPosition(Vec2(offsetX, offsetY));

        // 为每张卡牌创建触摸监听器（只有顶部卡牌响应点击）
        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(false);
        listener->onTouchBegan = [this, cardView, count](Touch* touch, Event* event) -> bool {
            // 只有顶部卡牌响应点击
            if (count != (int)_cardViews.size()) return false;

            Vec2 localPos = cardView->convertToNodeSpace(touch->getLocation());
            Rect bounds(0, 0, kCardWidth, kCardHeight);
            return bounds.containsPoint(localPos);
        };
        listener->onTouchEnded = [this](Touch* touch, Event* event) {
            CCLOG("Stack clicked");
            if (this->_onClickCallback) {
                this->_onClickCallback();
            }
        };
        _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, cardView);

        this->addChild(cardView);
        _cardViews.push_back(cardView);
        count++;
    }

    CCLOG("StackView::initStack - total added: %d", count);
}

CardView* StackView::getTopCard() {
    return _cardViews.empty() ? nullptr : _cardViews.back();
}

void StackView::popTopCard() {
    if (!_cardViews.empty()) {
        _eventDispatcher->removeEventListenersForTarget(_cardViews.back());
        _cardViews.back()->removeFromParent();
        _cardViews.pop_back();
    }
}

void StackView::pushCard(CardView* cardView) {
    float offset = _cardViews.size() * 3.0f;
    cardView->setPosition(Vec2(offset, offset));

    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(false);
    listener->onTouchBegan = [this, cardView](Touch* touch, Event* event) -> bool {
        // 只有顶部卡牌可以响应点击
        if (cardView != _cardViews.back()) return false;

        Vec2 localPos = cardView->convertToNodeSpace(touch->getLocation());
        Rect bounds(0, 0, kCardWidth, kCardHeight);
        return bounds.containsPoint(localPos);
    };
    listener->onTouchEnded = [this](Touch* touch, Event* event) {
        if (this->_onClickCallback) {
            this->_onClickCallback();
        }
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, cardView);

    this->addChild(cardView);
    _cardViews.push_back(cardView);
}

void StackView::removeCardById(int cardId) {
    for (auto it = _cardViews.begin(); it != _cardViews.end(); ++it) {
        if ((*it)->getCardModel()->cardId == cardId) {
            _eventDispatcher->removeEventListenersForTarget(*it);
            (*it)->removeFromParent();
            _cardViews.erase(it);
            break;
        }
    }
}

void StackView::setOnClickCallback(const std::function<void()>& callback) {
    _onClickCallback = callback;
}