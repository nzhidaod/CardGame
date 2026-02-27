#ifndef __APP_DELEGATE_H__
#define __APP_DELEGATE_H__

#include "cocos2d.h"

/**
 * @brief 应用程序委托类
 * @details 管理应用程序生命周期和OpenGL视图初始化
 * 设置设计分辨率和创建游戏场景
 * @note 继承自cocos2d::Application，处理系统级事件
 */
class AppDelegate : private cocos2d::Application {
public:
    /**
     * @brief 构造函数
     */
    AppDelegate();

    /**
     * @brief 析构函数
     */
    virtual ~AppDelegate();

    /**
     * @brief 初始化OpenGL上下文属性
     */
    virtual void initGLContextAttrs();

    /**
     * @brief 应用程序启动完成回调
     * @return bool 是否成功启动
     * @details 创建窗口、设置分辨率、初始化游戏场景
     */
    virtual bool applicationDidFinishLaunching();

    /**
     * @brief 应用程序进入后台回调
     */
    virtual void applicationDidEnterBackground();

    /**
     * @brief 应用程序恢复前台回调
     */
    virtual void applicationWillEnterForeground();
};

#endif