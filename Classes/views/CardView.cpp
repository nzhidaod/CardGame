/**
 * @file CardView.cpp
 * @brief 卡牌视图实现
 */

#include "CardView.h"

USING_NS_CC;

CardView* CardView::create(CardModel* model) {
    if (!model) {
        CCLOG("CardView::create - model is null!");
        return nullptr;
    }

    CardView* ret = new (std::nothrow) CardView();
    if (ret && ret->init(model)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool CardView::init(CardModel* model) {
    if (!Node::init()) {
        return false;
    }

    _cardModel = model;

    CCLOG("CardView::init - cardId=%d, face=%d, suit=%d",
        model->cardId, (int)model->face, (int)model->suit);

    // 设置锚点为左下角，方便定位
    this->setAnchorPoint(Vec2(0, 0));

    // 设置节点大小（用于触摸检测）
    this->setContentSize(Size(kCardWidth, kCardHeight));

    // 创建背景
    _background = Sprite::create("cards/card_general.png");
    if (!_background) {
        CCLOG("Failed to load card_general.png, using default");
        _background = Sprite::create();
        _background->setTextureRect(Rect(0, 0, kCardWidth, kCardHeight));
        _background->setColor(Color3B::WHITE);
    }
    _background->setAnchorPoint(Vec2(0, 0));
    _background->setPosition(Vec2(0, 0));
    this->addChild(_background, 0);

    // 创建花色图标
    std::string suitFile = getSuitImageName(model->suit);
    _suitSprite = Sprite::create(suitFile);
    if (_suitSprite) {
        _suitSprite->setPosition(Vec2(kCardWidth / 2, kCardHeight / 2));
        _suitSprite->setScale(0.6f);
        this->addChild(_suitSprite, 1);
    }

    // 创建点数数字
    bool isRed = (model->suit == CST_DIAMONDS || model->suit == CST_HEARTS);
    std::string faceFile = getFaceImageName(model->face, isRed);
    _faceSprite = Sprite::create(faceFile);
    if (_faceSprite) {
        _faceSprite->setPosition(Vec2(30, kCardHeight - 30));
        _faceSprite->setScale(0.4f);
        this->addChild(_faceSprite, 2);

        // 右下角倒转
        auto faceSprite2 = Sprite::create(faceFile);
        faceSprite2->setPosition(Vec2(kCardWidth - 30, 30));
        faceSprite2->setScale(0.4f);
        faceSprite2->setRotation(180);
        this->addChild(faceSprite2, 2);
    }

    // 设置位置
    this->setPosition(model->position);
    this->setVisible(true);

    return true;
}

std::string CardView::getFaceImageName(CardFaceType face, bool isRed) {
    const char* faceNames[] = { "A", "2", "3", "4", "5", "6", "7",
                               "8", "9", "10", "J", "Q", "K" };

    if (face < CFT_ACE || face >= CFT_NUM_CARD_FACE_TYPES) {
        return "";
    }

    const char* faceStr = faceNames[static_cast<int>(face)];
    const char* colorStr = isRed ? "red" : "black";

    return StringUtils::format("cards/big/big_%s_%s.png", colorStr, faceStr);
}

std::string CardView::getSuitImageName(CardSuitType suit) {
    const char* suitNames[] = { "club", "diamond", "heart", "spade" };

    if (suit >= CST_CLUBS && suit <= CST_SPADES) {
        return StringUtils::format("cards/suits/%s.png", suitNames[static_cast<int>(suit)]);
    }

    return "";
}

void CardView::updateDisplay() {
    this->setVisible(!_cardModel->isMatched);
    this->setPosition(_cardModel->position);
}

void CardView::moveTo(const Vec2& targetPos, float duration,
    const std::function<void()>& callback) {
    auto move = MoveTo::create(duration, targetPos);
    auto seq = Sequence::create(move,
        CallFunc::create([this, targetPos, callback]() {
            _cardModel->position = targetPos;
            if (callback) {
                callback();
            }
            }), nullptr);
    this->runAction(seq);
}

void CardView::setOnClickCallback(const std::function<void(int)>& callback) {
    _onClickCallback = callback;
}