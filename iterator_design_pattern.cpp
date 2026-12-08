#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <map>
#include <numeric>
#include <stack>
#include <queue>
#include <unordered_set>
#include <tuple>
#include <cmath>
#include <set>
#include <climits>
using namespace std;

/*
    Iterator Design pattern

    This design Pattern is used to abstract the iteration logic and Provide a mechanism to iterator 
    the underlying data structure without showing actual implementation of data structure.
*/

// iterator interface
class Iterator_{
public:
    virtual void prev() = 0;
    virtual bool has_prev() = 0;
    virtual void next() = 0;
    virtual bool has_next() = 0;
    virtual int getVal() = 0;
};

//iterable interface
class Iterable{
public:
    virtual Iterator_* get_iterator() = 0;
};

class LLNode : public Iterable{
public:
    LLNode* prev;
    int val;
    LLNode* next;
    LLNode(int v){
        this->val = v;
        this->prev = nullptr;
        this->next = nullptr;
    }

    int getVal(){
        return this->val;
    }

    void setNext(LLNode* nxt){
        this->next = nxt;
    }

    void setPrev(LLNode* prv){
        this->prev = prv;
    }

    Iterator_* get_iterator() override;
};

class LL_Iterator : public Iterator_{
private:
    LLNode* curr;
public:

    LL_Iterator(LLNode* node){
        this->curr = node;
    }

    void prev()override{
        if(!this->has_prev()) throw "Reference Error : No Previous Node.";
        curr = curr->prev;
    }

    bool has_prev()override{
        return curr->prev != nullptr;
    }
    void next()override{
        if(!this->has_next()) throw "Reference Error : No Next Node.";
        curr = curr->next;
    }
    bool has_next()override{
        return curr->next != nullptr;
    }

    int getVal()override{
        return curr->val;
    }
};

Iterator_*  LLNode::get_iterator(){
    return new LL_Iterator(this);
}

int main(){
    LLNode* node = new LLNode(-2);
    LLNode* node2 = new LLNode(-1);
    LLNode* node3 = new LLNode(0);
    LLNode* node4 = new LLNode(1);
    LLNode* node5 = new LLNode(2);
    node->setNext(node2);
    node2->setNext(node3);
    node3->setNext(node4);
    node4->setNext(node5);

    node5->setPrev(node4);
    node4->setPrev(node3);
    node3->setPrev(node2);
    node2->setPrev(node);


    Iterator_* it = node3->get_iterator();
    cout<<it->getVal()<<endl; // 0


    cout<<it->has_next()<<endl; // 1
    it->next();
    cout<<it->getVal()<<endl; // 1


    cout<<it->has_next()<<endl; // 1
    it->next();
    cout<<it->getVal()<<endl; // 2

    cout<<it->has_next()<<endl; // 0


    cout<<it->has_prev()<<endl; //1
    it->prev();
    cout<<it->getVal()<<endl; // 1

    cout<<it->has_prev()<<endl; //1
    it->prev();
    cout<<it->getVal()<<endl; // 0

    cout<<it->has_prev()<<endl; //1
    it->prev();
    cout<<it->getVal()<<endl; // -1

    cout<<it->has_prev()<<endl; //1
    it->prev();
    cout<<it->getVal()<<endl; // -2

    cout<<it->has_prev()<<endl; // 0
    return 0;
}