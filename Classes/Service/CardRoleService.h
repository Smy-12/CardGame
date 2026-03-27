#pragma once

//卡牌之间匹配规则
class CardRuleService {
public:
    static bool canMatch(int a, int b) {
        return (a - b) == 1 || (a - b) == -1;
    }
};
