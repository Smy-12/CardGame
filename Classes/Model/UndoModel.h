#pragma once
#include"CardModel.h"

//一条移动记录
class MoveRecord {
public:
    int cardId;//当前记录对应的卡牌id
    int prevTopId;//上一个顶部卡牌id
    CardZone prevZone;//当前卡牌的移动前所在区域
    cocos2d::Vec2 prevPos;//当前卡牌的移动前所在位置
    int preOrder;//当前卡牌的移动前的层级
};