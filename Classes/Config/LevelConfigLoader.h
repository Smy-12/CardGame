#pragma once
#pragma once
#include"./Model/CardModel.h"
#include"./Model/GameModel.h"
#include"./view/GameView.h"
#include<string>
#include "json/document.h"


class LevelConfigLoader {
public:
    //用于初始化所有卡牌的层级 自创建顺序，由小到大递增
    static int curZOrder;
    static GameModel loadFromFile(const std::string& filename) {
        GameModel model;

        std::string jsonStr = cocos2d::FileUtils::getInstance()
            ->getStringFromFile(filename);

        if (jsonStr.empty()) {
            CCLOG("File read failed!");
            return model;
        }

        rapidjson::Document doc;
        doc.Parse(jsonStr.c_str());

        if (doc.HasParseError()) {
            CCLOG("File phase failed!");
            return model;
        }

        int id = 0;

        initPlayerFieldCard(doc, id, model);

        initStackFieldCard(doc, id, model);
         
        if (!model.cards.empty()) {
            model.topCardId = model.cards.back().id;
            model.cards.back().position = GameView::topCardPos;
        }
        return model;
    }

    static void initPlayerFieldCard(rapidjson::Document& doc, int& id, GameModel& model) {
        if (doc.HasMember("Playfield")) {
            for (auto& v : doc["Playfield"].GetArray()) {

                CardModel card;
                card.id = id++;
                card.value = (CardFaceType)v["CardFace"].GetInt();
                card.suit = (CardSuitType)v["CardSuit"].GetInt();
                card.zone = CardZone::PlayerField;
                card.zOrder = curZOrder;
                curZOrder++;
                card.position = cocos2d::Vec2(
                    v["Position"]["x"].GetFloat(),
                    v["Position"]["y"].GetFloat() + 580
                );

                model.cards.push_back(card);
            }
        }
    }
    static void initStackFieldCard(rapidjson::Document& doc, int& id, GameModel& model) {
        cocos2d::Vec2 startPos = { 200, 200 };
        cocos2d::Vec2 offset = { 150, 0 };
        if (doc.HasMember("Stack")) {
            for (auto& v : doc["Stack"].GetArray()) {

                CardModel card;
                card.id = id++;
                card.value = (CardFaceType)v["CardFace"].GetInt();
                card.suit = (CardSuitType)v["CardSuit"].GetInt();
                card.zone = CardZone::StackField;

                card.position = startPos;
                startPos += offset;

                model.cards.push_back(card);
            }
        }
    }
};
int LevelConfigLoader::curZOrder = 1;