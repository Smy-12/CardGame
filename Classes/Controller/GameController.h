#pragma once
#include"./Model/GameModel.h"
#include"./View/GameView.h"
#include"./Manager/UndoManager.h"
#include"./Service/CardRoleService.h"
#include"./Service/GameModelService.h"
class GameController {
public:
    GameModel model;
    GameView* view;
    UndoManager undo;
    int curZ_Order = 4;
    void init(GameView* v, GameModel m) {
        view = v;
        model = m;

        for (auto& c : model.cards) {
            view->addCard(c);

            view->views[c.id]->onClick = [this](int id) {
                this->onCardClick(id);
            };
        }
    }

    void GameController::onCardClick(int cardId) {

        auto* card = GameModelService::getCard(model, cardId);
        auto* top = GameModelService::getCard(model, model.topCardId);

        if (!card || !top) return;

        if (card->zone == CardZone::PlayerField) {

            int diff = abs(card->value - top->value);

            if (diff <= 1) {

                CCLOG("Match success");

                // 记录Undo
                MoveRecord r{ cardId, model.topCardId, card->zone, card->position ,card->zOrder };
                undo.push(r);

                // 更新Model
                card->zone = CardZone::StackField;
                card->position = view->topCardPos;

                model.topCardId = cardId;

                // 更新View（动画）
                view->moveCard(cardId, view->topCardPos);
                view->views[cardId]->setZOrder(curZ_Order);
                curZ_Order++;
            }
            else {
                CCLOG("Match failed");
            }
        }
        else if (card->zone == CardZone::StackField) {

            if (cardId == model.topCardId) {
                CCLOG("Click top card, ignore");
                return;
            }

            CCLOG("Stack card move to top");

            MoveRecord r{ cardId, model.topCardId, card->zone, card->position };
            undo.push(r);

            // 更新Model
            card->position = view->topCardPos;
            model.topCardId = cardId;

            // 动画
            view->moveCard(cardId, view->topCardPos);
            view->views[cardId]->setZOrder(curZ_Order);
            curZ_Order++;
        }
    }

    //处理undo
    void undoAction() {
        if (!undo.canUndo()) return;

        auto r = undo.pop();

        auto* card = GameModelService::getCard(model, r.cardId);

        card->zone = r.prevZone;
        card->position = r.prevPos;
        model.topCardId = r.prevTopId;
        card->zOrder = r.preOrder;

        auto cardView = view->views[r.cardId];
        cardView->setZOrder(card->zOrder);
        view->moveCard(r.cardId, r.prevPos);

        curZ_Order--;
    }
};