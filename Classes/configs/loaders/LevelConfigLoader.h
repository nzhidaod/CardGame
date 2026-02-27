#ifndef __LEVEL_CONFIG_LOADER_H__
#define __LEVEL_CONFIG_LOADER_H__

#include "configs/models/LevelConfig.h"

/**
 * @brief 关卡配置加载器类
 * @details 负责从JSON文件加载关卡配置数据
 * 将磁盘上的静态配置解析为LevelConfig对象
 * @note 属于configs层，提供静态工具方法
 * 不持有数据，无状态服务类
 */
class LevelConfigLoader {
public:
    /**
     * @brief 加载指定关卡的配置
     * @param levelId 关卡ID，对应levels/level_{id}.json文件
     * @return LevelConfig 解析后的关卡配置对象
     * @note 从resources/levels/目录读取JSON文件
     * 文件格式错误时可能返回空配置或触发断言
     */
    static LevelConfig loadLevelConfig(int levelId);
};

#endif