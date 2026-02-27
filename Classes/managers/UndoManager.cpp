/**
 * @file UndoManager.cpp
 * @brief 撤销管理器实现
 */

#include "UndoManager.h"
#include "views/GameView.h"

USING_NS_CC;

void UndoManager::init(GameModel* model) {
    _gameModel = model;
    _undoModel.clear();
}

void UndoManager::recordStackToTray(CardModel* card, CardModel* prevTray) {
    UndoRecord record;
    record.actionType = ActionType::STACK_TO_TRAY;
    record.cardId = card->cardId;
    record.fromPosition = card->position;
    record.toPosition = Vec2(540, 290);
    record.previousTrayCardId = prevTray ? prevTray->cardId : -1;
    _undoModel.pushRecord(record);
}

void UndoManager::recordPlayfieldToTray(CardModel* card, CardModel* prevTray) {
    recordPlayfieldToTray(card, prevTray, card->position);
}

void UndoManager::recordPlayfieldToTray(CardModel* card, CardModel* prevTray, const Vec2& fromPos) {
    UndoRecord record;
    record.actionType = ActionType::PLAYFIELD_TO_TRAY;
    record.cardId = card->cardId;
    record.fromPosition = fromPos;
    record.toPosition = Vec2(540, 290);
    record.previousTrayCardId = prevTray ? prevTray->cardId : -1;
    _undoModel.pushRecord(record);
}

void UndoManager::undo(GameView* gameView) {
    if (!_undoModel.canUndo()) return;

    UndoRecord record = _undoModel.popRecord();
    animateUndo(record, gameView);
}

void UndoManager::animateUndo(const UndoRecord& record, GameView* gameView) {
    auto trayView = gameView->getTrayCardView();
    if (!trayView) return;

    // 计算目标位置（世界坐标）
    Vec2 targetWorldPos;
    if (record.actionType == ActionType::PLAYFIELD_TO_TRAY) {
        targetWorldPos = gameView->getPlayFieldView()->convertToWorldSpace(record.fromPosition);
    }
    else {
        targetWorldPos = record.fromPosition;
    }

    trayView->moveTo(targetWorldPos, 0.3f, [this, record, gameView]() {
        restoreStateAfterUndo(record, gameView);
        });
}

void UndoManager::restoreStateAfterUndo(const UndoRecord& record, GameView* gameView) {
    CardModel* card = findCardById(record.cardId);
    if (card) {
        card->isMatched = false;
        card->position = record.fromPosition;

        if (record.actionType == ActionType::PLAYFIELD_TO_TRAY) {
            auto playFieldView = gameView->getPlayFieldView();
            if (playFieldView) {
                auto cardView = CardView::create(card);
                playFieldView->addCardView(card->cardId, cardView);
            }
        }
        else if (record.actionType == ActionType::STACK_TO_TRAY) {
            auto stackView = gameView->getStackView();
            if (stackView) {
                auto cardView = CardView::create(card);
                stackView->pushCard(cardView);
            }
        }
    }

    // 恢复之前的底牌
    CardModel* prevTray = findCardById(record.previousTrayCardId);
    _gameModel->currentTrayCard = prevTray;

    if (prevTray) {
        prevTray->isMatched = true;
        auto newTrayView = CardView::create(prevTray);
        gameView->updateTrayCard(newTrayView);
    }
    else {
        gameView->clearTrayCard();
    }
}

CardModel* UndoManager::findCardById(int cardId) {
    if (cardId < 0) return nullptr;

    for (auto& c : _gameModel->playfieldCards) {
        if (c.cardId == cardId) {
            return &c;
        }
    }
    for (auto& c : _gameModel->stackCards) {
        if (c.cardId == cardId) {
            return &c;
        }
    }
    return nullptr;
}