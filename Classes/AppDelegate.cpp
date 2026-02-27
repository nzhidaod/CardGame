/**
 * @file AppDelegate.cpp
 * @brief 应用程序委托实现
 */

#include "AppDelegate.h"
#include "controllers/GameController.h"

USING_NS_CC;

// 窗口缩放因子：根据屏幕高度调整
// 如果屏幕高度 >= 2080，使用 1.0，否则使用 0.5
const float WINDOW_SCALE_FACTOR = 0.5f;

AppDelegate::AppDelegate() {}

AppDelegate::~AppDelegate() {}

void AppDelegate::initGLContextAttrs() {
    GLContextAttrs glContextAttrs = { 8, 8, 8, 8, 24, 8, 0 };
    GLView::setGLContextAttrs(glContextAttrs);
}

bool AppDelegate::applicationDidFinishLaunching() {
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();

    if (!glview) {
        // 使用缩放因子创建窗口
        // 设计分辨率 1080*2080，实际窗口大小根据缩放因子调整
        glview = GLViewImpl::createWithRect("Test",
            Rect(0, 0, 1080, 2080), WINDOW_SCALE_FACTOR);
        director->setOpenGLView(glview);

        CCLOG("Window created: design=1080x2080, scale=%.1f, actual=%.0fx%.0f",
            WINDOW_SCALE_FACTOR,
            1080 * WINDOW_SCALE_FACTOR,
            2080 * WINDOW_SCALE_FACTOR);
    }

    // 严格设置设计分辨率为 1080*2080
    glview->setDesignResolutionSize(1080, 2080, ResolutionPolicy::FIXED_WIDTH);

    // 创建场景并启动游戏
    auto scene = Scene::create();
    auto gameController = new GameController();
    gameController->startGame(1, scene);

    director->runWithScene(scene);
    return true;
}

void AppDelegate::applicationDidEnterBackground() {
    Director::getInstance()->stopAnimation();
}

void AppDelegate::applicationWillEnterForeground() {
    Director::getInstance()->startAnimation();
}