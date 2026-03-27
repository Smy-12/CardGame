#pragma once
#include "./Model/GameModel.h"

//获取指定卡牌
class GameModelService {
public:
    //根据唯一id获取对应牌
    static CardModel* getCard(GameModel& model, int id) {
        for (auto& c : model.cards)
            if (c.id == id) return &c;
        return nullptr;
    }
};