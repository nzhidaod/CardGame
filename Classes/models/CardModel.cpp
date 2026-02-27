/**
 * @file CardModel.cpp
 * @brief 卡牌数据模型实现
 */

#include "CardModel.h"

bool CardModel::canMatch(const CardModel& other) const {
    int thisValue = this->getFaceValue();   // 1-13 (A=1, K=13)
    int otherValue = other.getFaceValue();

    int diff = abs(thisValue - otherValue);

    // 差值为1表示相邻，差值为12表示A和K循环匹配（1和13相差12）
    return diff == 1 || diff == 12;
}