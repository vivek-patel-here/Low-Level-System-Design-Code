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
Memento Design Pattern

These patterns are used in scenario where we want to save a snap shot of the state.
There 3 major component of this pattern :
 - Originator - source of memento 
 - Memento - state
 - caretaker - memento Manager

Examples : DB Transactions , Version Control System , Undo - redo Feature etc.

*/

class Memento{
private:
    unordered_map<int,string> state;
public:
    Memento(unordered_map<int,string> &state){
        this->state = state;
    }

    unordered_map<int,string> getState(){
        return this->state;
    }
};

// originator
class DB{
private:
    unordered_map<int,string> state;
public:

    void display(){
        for(auto el : state) cout<<el.first <<" : "<<el.second<<endl;
    }

    void insert(int key,string val){
        if(state.find(key)!=state.end()){
            cout<<"Insertion Failed , Duplicate key found!"<<endl;
            return ;
        }
        state[key] = val;
        cout<<"Insertion successful !"<<endl;
    }

    void update(int key ,string val){
        if(state.find(key)==state.end()){
            cout<<"Updation Failed , Duplicate key found!"<<endl;
            return ;
        }
        state[key] = val;
        cout<<"Updation successful !"<<endl;

    }

    void delete_(int key){
        auto it = state.find(key);
        if(it!=state.end()){
            state.erase(it);
        }
        cout<<"Deletion successful !"<<endl;
    }

    Memento* createMemento(){
        return new Memento(state);
    }

    void restore(Memento* m){
        this->state = m->getState();
    }
};

class Caretaker{
private:
    Memento* m;
public:
    Caretaker(){
        this->m = nullptr;
    }
    void beginTxn(DB* db){
        if(m==nullptr){
            this->m = db->createMemento();
        }
    }

    void rollback(DB* db){
        if(m!=nullptr){
            db->restore(m);
            delete m;
            m =nullptr;
            cout<<"RolledBack Successful.\n";
            return;
        }
        cout<<"No Backup Available.\n";
    }
    
    void commit(){
        if(m!=nullptr){
            delete m;
            m=nullptr;
            cout<<"Commit Successful.\n";
            return;
        }
        cout<<"Commit Failed.\n";
    }
    
};




int main(){

    DB* db = new DB();
    Caretaker* ct = new Caretaker();

    ct->beginTxn(db);
    db->insert(1,"vivek");
    db->insert(2,"Deepak");
    db->insert(3,"Shivam");
    ct->commit();

    db->display();

    ct->beginTxn(db);
    db->insert(4,"Keshav");
    db->insert(5,"Ankur");

    // some error occurred , now ct will rollback the db to prev state
    ct->rollback(db);

    db->display();

    return 0;
}