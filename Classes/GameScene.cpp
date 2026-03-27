#include "GameScene.h"
#include "./View/CardView.h"
#include"./Controller/GameController.h"
#include "./Config/LevelConfigLoader.h"

USING_NS_CC;

Scene* GameScene::createScene() {
    return GameScene::create();
}

bool GameScene::init() {
    if (!Scene::init()) return false;

    //1.创建 View
    auto gameView = new GameView();
    gameView->init();        
    this->addChild(gameView);   
    //2.保存所有卡牌数据 
    GameModel model = LevelConfigLoader::loadFromFile("level1.json");

    //3.创建 Controller
    auto controller = new GameController();
    controller->init(gameView, model);

    //4.创建undo按钮及其功能
    auto label = Label::createWithSystemFont("Undo", "Arial", 40);
    label->setPosition(Vec2(800, 100));
    this->addChild(label);

    auto listener = EventListenerTouchOneByOne::create();
    listener->onTouchBegan = [label, controller](Touch* t, Event*) {
        if (label->getBoundingBox().containsPoint(t->getLocation())) {
            controller->undoAction();
        }
        return false;
        };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, label);


    return true;
}