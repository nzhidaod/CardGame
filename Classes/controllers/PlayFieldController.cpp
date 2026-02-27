/**
 * @file PlayFieldController.cpp
 * @brief 主牌区控制器实现
 */

#include "controllers/PlayFieldController.h"
#include "views/GameView.h"
#include "views/CardView.h"

USING_NS_CC;

void PlayFieldController::init(GameModel* model, UndoManager* undoManager) {
    _gameModel = model;
    _undoManager = undoManager;
}

void PlayFieldController::handleCardClick(int cardId, GameView* gameView) {
    CardModel* card = findCardById(cardId);
    if (!card || card->isMatched) return;
    if (!canMatch(card)) return;

    // 获取卡牌当前位置（相对于PlayFieldView的坐标）
    auto playFieldView = gameView->getPlayFieldView();
    auto cardView = playFieldView->getCardView(cardId);
    Vec2 relativePos = cardView ? cardView->getPosition() : card->position;

    // 记录撤销信息（使用相对坐标）
    _undoManager->recordPlayfieldToTray(card, _gameModel->currentTrayCard, relativePos);
    executeMatch(card, gameView);
}

CardModel* PlayFieldController::findCardById(int cardId) {
    for (auto& c : _gameModel->playfieldCards) {
        if (c.cardId == cardId) {
            return &c;
        }
    }
    return nullptr;
}

bool PlayFieldController::canMatch(CardModel* card) {
    if (!_gameModel->currentTrayCard) return false;
    return card->canMatch(*_gameModel->currentTrayCard);
}

void PlayFieldController::executeMatch(CardModel* card, GameView* gameView) {
    auto playFieldView = gameView->getPlayFieldView();
    auto cardView = playFieldView->getCardView(card->cardId);
    Vec2 fromPos = cardView ? cardView->getPosition() : card->position;

    // 转换为世界坐标用于动画
    Vec2 worldPos = playFieldView->convertToWorldSpace(fromPos);

    gameView->playMatchAnimation(card->cardId, worldPos, [this, card, gameView]() {
        card->isMatched = true;
        _gameModel->currentTrayCard = card;

        gameView->updateTrayCard(CardView::create(card));
        gameView->getPlayFieldView()->removeCard(card->cardId);
        });
}