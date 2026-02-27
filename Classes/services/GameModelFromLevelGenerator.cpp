#include "GameModelFromLevelGenerator.h"

GameModel* GameModelFromLevelGenerator::generateGameModel(const LevelConfig& config) {
    auto model = new GameModel();
    
    int cardId = 0;
    
    for (const auto& cardConfig : config.playfieldCards) {
        CardModel card(
            cardId++,
            static_cast<CardFaceType>(cardConfig.cardFace),
            static_cast<CardSuitType>(cardConfig.cardSuit)
        );
        card.position = cardConfig.position;
        model->playfieldCards.push_back(card);
    }
    
    for (const auto& cardConfig : config.stackCards) {
        CardModel card(
            cardId++,
            static_cast<CardFaceType>(cardConfig.cardFace),
            static_cast<CardSuitType>(cardConfig.cardSuit)
        );
        model->stackCards.push_back(card);
    }
    
    return model;
}