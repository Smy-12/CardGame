#pragma once
#include"cocos2d.h"

// 花色类型
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,      // 梅花
    CST_DIAMONDS,   // 方块
    CST_HEARTS,     // 红桃
    CST_SPADES,     // 黑桃
    CST_NUM_CARD_SUIT_TYPES
};

// 正面类型
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};

//卡牌所在区域
enum CardZone {
    PlayerField,
    StackField
};

//存储卡片的数据
class CardModel {
public:
    int id;//卡片的唯一标识
    CardFaceType value;//卡牌点数
    CardSuitType suit;//卡牌花色

    int zOrder;//卡牌层级
    CardZone zone;//卡牌所在区域
    cocos2d::Vec2 position;//卡牌所在位置
};