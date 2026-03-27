#pragma once
#include"CardView.h"
#include"./Model/CardModel.h"

USING_NS_CC;

//负责管理所有卡牌视图
class GameView : public Node {
public:
    //存储所有卡牌视图，并保存id->卡牌视图的映射关系
    std::unordered_map<int, CardView*> views;

    static Vec2 topCardPos;//记录顶部牌的位置

    //添加卡牌视图方法，并初始化卡牌视图位置
    void addCard(CardModel& model) {
        auto v = CardView::create(model.id, model.value, model.suit);
        v->setPosition(model.position);
        this->addChild(v);

        views[model.id] = v;
    }

    //移动卡牌视图方法
    void moveCard(int id, Vec2 pos) {
        views[id]->moveTo(pos);
    }   
};
Vec2 GameView::topCardPos = { 600.f, 200.f };