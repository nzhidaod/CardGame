/**
 * @file GameModel.cpp
 * @brief 游戏数据模型实现
 */

#include "GameModel.h"

std::vector<CardModel*> GameModel::getAvailablePlayfieldCards() {
    std::vector<CardModel*> available;
    for (auto& card : playfieldCards) {
        if (!card.isMatched && card.isFaceUp) {
            available.push_back(&card);
        }
    }
    return available;
}

bool GameModel::isWin() const {
    for (const auto& card : playfieldCards) {
        if (!card.isMatched) return false;
    }
    return true;
}