#pragma once
#include"./Model/CardModel.h"
USING_NS_CC;

//卡牌视图，管理卡牌图片与动画
class CardView : public cocos2d::Sprite {
public:
    int cardId;//当前卡牌视图对应的id
    std::function<void(int)> onClick;//卡牌响应点击方法
    cocos2d::Sprite* bg;//底图区域，响应点击

    //根据点数与花色创建卡牌视图，同时保存id
    static CardView* create(int id, CardFaceType value, CardSuitType suit) {
        auto v = new CardView();
        if (v && v->init(id, value, suit)) {
            v->autorelease();
            return v;
        }
        delete v;
        return nullptr;
    }
    bool init(int id, CardFaceType value, CardSuitType suit) {
        cardId = id;
        //卡牌图片相关参数
        const float kcardW = 182;
        const float kcardH = 282;

        const float khalfW = kcardW / 2.0f; // 91
        const float khalfH = kcardH / 2.0f; // 141

        const float kpadding = 10.0f;

        //加载底图
        bg = Sprite::create("res/card/card_general.png");
        bg->setPosition(Vec2::ZERO);
        this->addChild(bg, 0);

        //加载花色
        bool isBlack;//保存当前花色的颜色确定点数的颜色
        cocos2d::Sprite* suitSprite = checkSuit(suit, isBlack);
        suitSprite->setAnchorPoint(Vec2(1, 1));
        suitSprite->setPosition(
            Vec2(khalfW - kpadding, khalfH - kpadding)
        );
        this->addChild(suitSprite, 1);

        //加载点数
        auto [smallValue, bigValue] = checkValue(value, isBlack);
        //设置小点数位置
        smallValue->setAnchorPoint(Vec2(0, 1));
        smallValue->setPosition(
            Vec2(-khalfW + kpadding, khalfH - kpadding)
        );
        this->addChild(smallValue, 1);
        //设置大点数位置
        bigValue->setAnchorPoint(Vec2(0.5, 0.5));
        bigValue->setPosition(Vec2(0, -25));
        this->addChild(bigValue, 1);

        //初始化触摸监听
        initTouch();

        return true;
    }

    //根据花色类型创建精灵，同时返回颜色结果
    Sprite* checkSuit(CardSuitType suit, bool& isBlack) {
        Sprite* suitSprite;
        switch (suit)
        {
        case CardSuitType::CST_CLUBS:
            suitSprite = Sprite::create("res/card/suits/club.png");
            isBlack = true;
            break;
        case CardSuitType::CST_DIAMONDS:
            suitSprite = Sprite::create("res/card/suits/diamond.png");
            isBlack = false;
            break;
        case CardSuitType::CST_HEARTS:
            suitSprite = Sprite::create("res/card/suits/heart.png");
            isBlack = false;
            break;
        case CardSuitType::CST_SPADES:
            suitSprite = Sprite::create("res/card/suits/spade.png");
            isBlack = true;
            break;
        default:
            suitSprite = nullptr;
        }
        return suitSprite;
    }
    //根据点数类型创建精灵
    std::pair<Sprite*, Sprite*> checkValue(CardFaceType value, bool isBlack) {
        const char strs[14] = { 'A','2','3','4','5','6','7','8','9','1','J','Q','K',0 };
        char c = strs[value];
        if (isBlack)
        {
            auto path = String::createWithFormat("res/card/number/small_black_%c.png", c);
            auto smallValue = Sprite::create(path->getCString());
            path = String::createWithFormat("res/card/number/big_black_%c.png", c);
            auto bigValue = Sprite::create(path->getCString());
            return std::make_pair(smallValue, bigValue);
        }
        else
        {
            auto path = String::createWithFormat("res/card/number/small_red_%c.png", c);
            auto smallValue = Sprite::create(path->getCString());
            path = String::createWithFormat("res/card/number/big_red_%c.png", c);
            auto bigValue = Sprite::create(path->getCString());
            return std::make_pair(smallValue, bigValue);
        }
        
    }
    //初始化触摸监听
    void initTouch() {
        auto listener = EventListenerTouchOneByOne::create();
        listener->onTouchBegan = [this](cocos2d::Touch* t, cocos2d::Event*) {

            Vec2 location = this->convertToNodeSpace(t->getLocation());

            Size size = bg->getContentSize();
            Rect rect = Rect(-size.width / 2, -size.height / 2, size.width, size.height);

            if (rect.containsPoint(location)) {

                CCLOG("Card Clicked: %d", cardId);

                if (onClick) onClick(cardId);

                return true;
            }

            return false;
            };

        _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    }

    void moveTo(Vec2 pos) {
        this->runAction(MoveTo::create(0.5f, pos));
    }
};
