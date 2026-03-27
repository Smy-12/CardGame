#pragma once
#include "./Model/UndoModel.h"
#include<stack>

//管理 回退记录 数据
class UndoManager {
    //所有回退记录
    std::stack<MoveRecord> history;

public:
    //添加一条回退记录
    void push(const MoveRecord& r) {
        history.push(r);
    }
    //判断是否还有回退记录
    bool canUndo() {
        return !history.empty();
    }
    //获取并删除当前顶部回退记录
    MoveRecord pop() {
        auto r = history.top();
        history.pop();
        return r;
    }
}; 
