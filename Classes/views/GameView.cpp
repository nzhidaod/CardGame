/**
 * @file GameView.cpp
 * @brief 游戏主视图实现
 */

#include "GameView.h"

USING_NS_CC;

GameView* GameView::create() {
    GameView* ret = new (std::nothrow) GameView();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool GameView::init() {
    if (!Layer::init()) return false;

    // 主牌区背景（棕色）：1080*1500，从 y=580 开始
    auto playfieldBg = LayerColor::create(Color4B(139, 90, 43, 255));
    playfieldBg->setContentSize(Size(1080, 1500));
    playfieldBg->setPosition(Vec2(0, 580));
    this->addChild(playfieldBg, -2);

    // 底牌区背景（紫色）：1080*580，从 y=0 开始
    auto trayBg = LayerColor::create(Color4B(128, 0, 128, 255));
    trayBg->setContentSize(Size(1080, 580));
    trayBg->setPosition(Vec2(0, 0));
    this->addChild(trayBg, -2);

    return true;
}

void GameView::initPlayField(PlayFieldView* view) {
    _playFieldView = view;
    this->addChild(view, 1);
}

void GameView::initStack(StackView* view) {
    _stackView = view;
    view->setPosition(Vec2(100, 200));
    this->addChild(view, 1);
}

void GameView::initTrayCard(CardView* card) {
    _trayCardView = card;
    card->setPosition(Vec2(540, 290));
    this->addChild(card, 1);
}

void GameView::updateTrayCard(CardView* newCard) {
    if (_trayCardView) {
        _trayCardView->removeFromParent();
    }
    _trayCardView = newCard;
    newCard->setPosition(Vec2(540, 290));
    this->addChild(newCard, 1);
}

void GameView::clearTrayCard() {
    if (_trayCardView) {
        _trayCardView->removeFromParent();
        _trayCardView = nullptr;
    }
}

void GameView::playMatchAnimation(int cardId, const Vec2& fromPos,
    const std::function<void()>& onComplete) {
    auto cardView = _playFieldView->getCardView(cardId);
    if (!cardView) return;

    cardView->setPosition(fromPos);
    cardView->moveTo(Vec2(540, 290), 0.3f, [this, cardView, onComplete]() {
        if (onComplete) onComplete();
        });
}

void GameView::createUndoButton(const std::function<void()>& callback) {
    auto button = MenuItemLabel::create(
        Label::createWithSystemFont("回退", "Arial", 50),
        [callback](Ref* sender) { if (callback) callback(); }
    );
    button->setPosition(Vec2(900, 290));

    auto menu = Menu::create(button, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 2);
}