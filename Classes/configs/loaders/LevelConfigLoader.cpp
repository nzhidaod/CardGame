/**
 * @file LevelConfigLoader.cpp
 * @brief 关卡配置加载器实现
 * @details 实现从JSON文件解析关卡配置的功能
 * 使用rapidjson库进行JSON解析
 */

#include "configs/loaders/LevelConfigLoader.h"
#include "json/document.h"

USING_NS_CC;

LevelConfig LevelConfigLoader::loadLevelConfig(int levelId) {
    LevelConfig config;

    // 构建关卡文件名
    std::string fileName = StringUtils::format("levels/level_%d.json", levelId);
    std::string jsonStr = FileUtils::getInstance()->getStringFromFile(fileName);

    // 解析JSON文档
    rapidjson::Document doc;
    doc.Parse<rapidjson::kParseDefaultFlags>(jsonStr.c_str());

    // 解析主牌区卡牌配置
    const rapidjson::Value& playfield = doc["Playfield"];
    for (auto& v : playfield.GetArray()) {
        CardConfig card;
        card.cardFace = v["CardFace"].GetInt();
        card.cardSuit = v["CardSuit"].GetInt();
        card.position = Vec2(v["Position"]["x"].GetFloat(),
            v["Position"]["y"].GetFloat());
        config.playfieldCards.push_back(card);
    }

    // 解析备用牌堆卡牌配置
    const rapidjson::Value& stack = doc["Stack"];
    for (auto& v : stack.GetArray()) {
        CardConfig card;
        card.cardFace = v["CardFace"].GetInt();
        card.cardSuit = v["CardSuit"].GetInt();
        card.position = Vec2(v["Position"]["x"].GetFloat(),
            v["Position"]["y"].GetFloat());
        config.stackCards.push_back(card);
    }

    return config;
}