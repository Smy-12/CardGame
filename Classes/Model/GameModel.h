#pragma once
#include<vector>
#include"CardModel.h"

//用于存储游戏里所有卡牌
class GameModel {
public:
    std::vector<CardModel> cards;//存储所有卡牌
    int topCardId = -1;//当前顶部卡牌id
};