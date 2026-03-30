//
// Created by HTY on 2025/12/27.
//
#ifndef FINAL_SRC_HPP
#define FINAL_SRC_HPP

#include <string>
#include <vector>
using namespace std;

class LinkedHashMap;
struct Node{
    Node* next=nullptr;
    Node* timePre=nullptr;
    Node* timeNext=nullptr;

    int key=0;
    string value;
};

struct Data{
    int key;
    string value;
};

vector<Data> traverseByTime(const LinkedHashMap& obj);
vector<Data> traverseByIndex(const LinkedHashMap& obj);

class LinkedHashMap{
    // todo: Modify "beg", "current" and related parts in the constructor as you wish.
    // todo: 你可以根据自己写链表的习惯修改或删除头尾节点并对应修改构造函数。
public:
    int len;
    Node** array;
    Node* beg;
    Node* current;
    // todo: define a function pointer called "forEachMethod"
    // to be pointed to function "traverseByTime" or "traverseByDict".
    // todo: 定义一个名为forEachMethod的函数指针，用于对应travelByTime和travelByDict函数。
    vector<Data> (*forEachMethod)(const LinkedHashMap&);// 函数指针
    LinkedHashMap(int _len_,bool forEachByTime){
        len=_len_;
        beg=new Node();
        current=beg;
        array=new Node*[len];
        for(int i=0;i<len;i++) {
            array[i] = new Node;
            array[i]->next = nullptr;
        }
        if(forEachByTime)
            forEachMethod=traverseByTime;
        else
            forEachMethod=traverseByIndex;
    }

    ~LinkedHashMap(){
        //todo
        Node* tmp = beg;
        while (tmp != current) {
            tmp = tmp->timeNext;
            delete beg;
            beg = tmp;
        }
        delete current;
        for (int i = 0; i < len; i++) {
            delete array[i];
        }
        delete [] array;
    }

    void insert(int key,string value){
        //todo
        Node* cur_head = array[key];
        Node* new_node = new Node;
        new_node->value = value;
        new_node->next = cur_head->next;
        new_node->key = key;
        cur_head->next = new_node;
        
        new_node->timePre = current;
        new_node->timeNext = nullptr;
        current->timeNext = new_node;
        current = new_node;
    }

    void remove(int key,string value){
        //todo
        Node* cur_head = array[key];
        Node* tmp = cur_head->next,*prev = cur_head;
        while (tmp != nullptr) {
            if (tmp->value == value) {
                prev->next = tmp->next;
                tmp->timePre->timeNext = tmp->timeNext;
                if (tmp->timeNext == nullptr) {
                    current = tmp->timePre;
                }
                else {
                    tmp->timeNext->timePre = tmp->timePre;
                }
                delete tmp;
                return;
            }
            else {
                tmp = tmp->next;
                prev = prev->next;
            }
        }
    }

    vector<string> ask(int key)const{
        //todo
        vector<string> ans{};
        int cnt = 0;
        Node* tmp = array[key]->next;
        while (tmp != nullptr) {
            ans.push_back(tmp->value);
            tmp = tmp->next;
        }
        return ans;
    }

    vector<Data> forEach()const{
        return forEachMethod(*this);
    }
};

vector<Data> traverseByTime(const LinkedHashMap& obj){
    //todo
    vector<Data> ans{};
    Node* cur = obj.beg->timeNext;
    while (cur != nullptr) {
        Data cur_data;
        cur_data.key = cur->key;
        cur_data.value = cur->value;
        ans.push_back(cur_data);
        cur = cur->timeNext;
    }
    return ans;
}

vector<Data> traverseByIndex(const LinkedHashMap& obj){
    //todo
    vector<Data> ans{};
    for (int i = 0; i < obj.len; i++) {
        Node* cur = obj.array[i]->next;
        while (cur != nullptr) {
            Data cur_data;
            cur_data.key = cur->key;
            cur_data.value = cur->value;
            ans.push_back(cur_data);
            cur = cur->next;
        }
    }
    return ans;
}

#endif //FINAL_SRC_HPP