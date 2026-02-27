/**
 * @file PlayFieldView.cpp
 * @brief 主牌区视图实现
 */

#include "PlayFieldView.h"

USING_NS_CC;

PlayFieldView* PlayFieldView::create() {
    PlayFieldView* ret = new (std::nothrow) PlayFieldView();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool PlayFieldView::init() {
    if (!Node::init()) return false;

    // 设置内容尺寸：1080*1500
    this->setContentSize(Size(1080, 1500));
    this->setAnchorPoint(Vec2(0, 0));

    return true;
}

void PlayFieldView::initCards(const std::vector<CardModel*>& cards) {
    CCLOG("PlayFieldView::initCards - adding %d cards", (int)cards.size());

    for (auto model : cards) {
        auto cardView = CardView::create(model);
        if (!cardView) {
            CCLOG("Failed to create CardView for card %d", model->cardId);
            continue;
        }

        // 将设计坐标（基于1080*2080的坐标系）转换为相对坐标
        Vec2 pos = model->position;

        // 如果y >= 580，减去580得到相对坐标
        if (pos.y >= 580) {
            pos.y = pos.y - 580;
        }

        // 确保在有效范围内
        pos.y = clampf(pos.y, 0, 1500 - kCardHeight);
        pos.x = clampf(pos.x, 0, 1080 - kCardWidth);

        cardView->setPosition(pos);

        // 添加触摸监听器
        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(false);
        listener->onTouchBegan = [cardView](Touch* touch, Event* event) -> bool {
            Vec2 worldPos = cardView->convertToWorldSpace(Vec2::ZERO);
            Rect bounds(worldPos.x, worldPos.y, kCardWidth, kCardHeight);
            return bounds.containsPoint(touch->getLocation());
        };
        listener->onTouchEnded = [this, cardView](Touch* touch, Event* event) {
            CCLOG("Card %d clicked", cardView->getCardModel()->cardId);
            if (this->_onCardClickCallback) {
                this->_onCardClickCallback(cardView->getCardModel()->cardId);
            }
        };

        _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, cardView);

        this->addChild(cardView);
        _cardViews[model->cardId] = cardView;

        CCLOG("PlayFieldView::initCards - Added card %d at (%.0f, %.0f) [relative], screen y will be %.0f",
            model->cardId, pos.x, pos.y, pos.y + 580);
    }
}

CardView* PlayFieldView::getCardView(int cardId) {
    auto it = _cardViews.find(cardId);
    return (it != _cardViews.end()) ? it->second : nullptr;
}

void PlayFieldView::removeCard(int cardId) {
    auto it = _cardViews.find(cardId);
    if (it != _cardViews.end()) {
        _eventDispatcher->removeEventListenersForTarget(it->second);
        it->second->removeFromParent();
        _cardViews.erase(it);
    }
}

void PlayFieldView::addCardView(int cardId, CardView* cardView) {
    removeCard(cardId);

    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(false);
    listener->onTouchBegan = [cardView](Touch* touch, Event* event) -> bool {
        Vec2 worldPos = cardView->convertToWorldSpace(Vec2::ZERO);
        Rect bounds(worldPos.x, worldPos.y, kCardWidth, kCardHeight);
        return bounds.containsPoint(touch->getLocation());
    };
    listener->onTouchEnded = [this, cardView](Touch* touch, Event* event) {
        if (this->_onCardClickCallback) {
            this->_onCardClickCallback(cardView->getCardModel()->cardId);
        }
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, cardView);

    this->addChild(cardView);
    _cardViews[cardId] = cardView;
}

void PlayFieldView::setOnCardClickCallback(const std::function<void(int)>& callback) {
    _onCardClickCallback = callback;
}