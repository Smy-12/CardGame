#pragma once
#include "cocos2d.h"
USING_NS_CC;

//负责场景加载
class GameScene : public Scene {
public:
    static Scene* createScene();
    virtual bool init();

    CREATE_FUNC(GameScene);
};