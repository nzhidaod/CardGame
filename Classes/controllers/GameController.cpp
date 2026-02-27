/**
 * @file GameController.cpp
 * @brief 游戏主控制器实现
 */

#include "GameController.h"
#include "PlayFieldController.h"
#include "StackController.h"
#include "managers/UndoManager.h"
#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h"

USING_NS_CC;

GameController::GameController()
    : _gameModel(nullptr)
    , _gameView(nullptr)
    , _playFieldController(nullptr)
    , _stackController(nullptr)
    , _undoManager(nullptr) {
}

GameController::~GameController() {
    CC_SAFE_DELETE(_gameModel);
    CC_SAFE_DELETE(_playFieldController);
    CC_SAFE_DELETE(_stackController);
    CC_SAFE_DELETE(_undoManager);
}

void GameController::startGame(int levelId, Node* parentNode) {
    // 加载关卡配置并生成游戏模型
    auto levelConfig = LevelConfigLoader::loadLevelConfig(levelId);
    _gameModel = GameModelFromLevelGenerator::generateGameModel(levelConfig);

    // 获取屏幕尺寸信息
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();
    auto frameSize = glview->getFrameSize();
    auto visibleSize = director->getVisibleSize();

    CCLOG("=== GameController::startGame ===");
    CCLOG("Frame size (window): %.0f x %.0f", frameSize.width, frameSize.height);
    CCLOG("Visible size (design): %.0f x %.0f", visibleSize.width, visibleSize.height);
    CCLOG("Playfield cards count: %d", (int)_gameModel->playfieldCards.size());
    for (auto& card : _gameModel->playfieldCards) {
        CCLOG("Card %d: face=%d, suit=%d, pos=(%.0f, %.0f)",
            card.cardId, (int)card.face, (int)card.suit,
            card.position.x, card.position.y);
    }

    initControllers();
    initViews(parentNode);
}

void GameController::initControllers() {
    _undoManager = new UndoManager();
    _undoManager->init(_gameModel);

    _playFieldController = new PlayFieldController();
    _playFieldController->init(_gameModel, _undoManager);

    _stackController = new StackController();
    _stackController->init(_gameModel, _undoManager);
}

void GameController::initViews(Node* parentNode) {
    _gameView = GameView::create();
    parentNode->addChild(_gameView);

    CCLOG("=== GameController::initViews ===");

    // 初始化主牌区视图
    auto playFieldView = PlayFieldView::create();
    playFieldView->setPosition(Vec2(0, 580));
    CCLOG("PlayFieldView position: (0, 580)");

    std::vector<CardModel*> playfieldPtrs;
    for (auto& card : _gameModel->playfieldCards) {
        playfieldPtrs.push_back(&card);
    }
    playFieldView->initCards(playfieldPtrs);
    _gameView->initPlayField(playFieldView);

    // 初始化备用牌堆视图
    auto stackView = StackView::create();
    stackView->setPosition(Vec2(100, 200));
    CCLOG("StackView position: (100, 200)");

    std::vector<CardModel*> stackPtrs;
    for (auto& card : _gameModel->stackCards) {
        stackPtrs.push_back(&card);
    }
    stackView->initStack(stackPtrs);
    _gameView->initStack(stackView);

    // 初始化底牌
    if (_gameModel->stackCards.size() >= 2) {
        auto& trayCard = _gameModel->stackCards[1];
        _gameModel->currentTrayCard = &trayCard;
        trayCard.isMatched = true;

        CCLOG("Initial tray card: id=%d, face=%d, suit=%d",
            trayCard.cardId, (int)trayCard.face, (int)trayCard.suit);

        auto trayView = CardView::create(&trayCard);
        _gameView->initTrayCard(trayView);

        stackView->removeCardById(trayCard.cardId);
    }

    // 设置主牌区点击回调
    playFieldView->setOnCardClickCallback(
        [this](int cardId) {
            CCLOG("Clicked playfield card: %d", cardId);
            _playFieldController->handleCardClick(cardId, _gameView);
        }
    );

    // 设置备用牌堆点击回调
    stackView->setOnClickCallback(
        [this]() {
            CCLOG("Clicked stack");
            _stackController->handleStackClick(_gameView);
        }
    );

    // 创建撤销按钮
    _gameView->createUndoButton([this]() {
        CCLOG("Clicked undo");
        _undoManager->undo(_gameView);
        });
}