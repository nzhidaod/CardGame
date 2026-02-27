/**
 * @file StackController.cpp
 * @brief 备用牌堆控制器实现
 */

#include "StackController.h"
#include "views/GameView.h"
#include "views/CardView.h"

USING_NS_CC;

void StackController::init(GameModel* model, UndoManager* undoManager) {
    _gameModel = model;
    _undoManager = undoManager;
}

void StackController::handleStackClick(GameView* gameView) {
    CardModel* newCard = nullptr;
    int cardIndex = -1;

    // 从后向前查找第一个未匹配且非当前底牌的卡牌
    for (int i = _gameModel->stackCards.size() - 1; i >= 0; i--) {
        auto& card = _gameModel->stackCards[i];
        if (&card == _gameModel->currentTrayCard) continue;
        if (card.isMatched) continue;

        newCard = &card;
        cardIndex = i;
        break;
    }

    if (!newCard) return;

    _undoManager->recordStackToTray(newCard, _gameModel->currentTrayCard);

    Vec2 startPos = Vec2(100, 200);
    if (auto trayView = gameView->getTrayCardView()) {
        startPos = trayView->getPosition();
    }

    auto cardView = CardView::create(newCard);
    cardView->setPosition(Vec2(100, 200));
    gameView->addChild(cardView);

    Vec2 trayPos = Vec2(540, 290);
    cardView->moveTo(trayPos, 0.3f, [this, newCard, gameView, cardIndex]() {
        newCard->isMatched = true;
        _gameModel->currentTrayCard = newCard;

        gameView->updateTrayCard(CardView::create(newCard));
        gameView->getStackView()->popTopCard();
        });
}