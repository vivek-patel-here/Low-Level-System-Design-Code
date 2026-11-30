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
#include <random>
using namespace std;


/*
Mediator Design Pattern
Mediator design pattern is used to facilitate the communication between group of user.
*/

/*
Problem Statement : Design a Chat system 
*/

string generateAlphanumericCode(int length) {
    const std::string characters = 
        "0123456789"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz";

    // Obtain a random seed from the hardware
    random_device rd;
    
    // Seed the Mersenne Twister engine
    mt19937 generator(rd());
    
    // Define a uniform distribution across the character set indices
    uniform_int_distribution<> distribution(0, characters.size() - 1);

    string randomCode;
    randomCode.reserve(length);

    for (int i = 0; i < length; ++i) {
        randomCode += characters[distribution(generator)];
    }

    return randomCode;
}

class Mediator;

class IUser{
private:
    Mediator* room;
public:
    string user_id;
    int age;

    IUser(){
        this->user_id = generateAlphanumericCode(8);
        this->age = 30;
    }

    void JoinRoom(Mediator* m);

    void receive(string user_id,string msg){
        cout<<user_id+" : "+msg<<endl;
    }

    void sendMsg(string msg,string to);

    void broadcast(string msg);
};

class Mediator{
private:
    unordered_map<string,IUser*> users;
public:
    void forwardMsg(string msg,string user){
        users[user]->receive(user,msg);
    }

    void JoinChat(IUser* newUser){
        string key = newUser->user_id;
        users[key] = newUser;
    }

    void LeaveChat(IUser* user){
        string key = user->user_id;
        users.erase(key);
    }

    void sendToAll(string msg,string from){
        for(auto &[_,ptr] : users){
            ptr->receive(from,msg);
        }
    }
};

void IUser::sendMsg(string msg,string to){
    this->room->forwardMsg(msg,to);
}

void IUser::broadcast(string msg){
    this->room->sendToAll(this->user_id,msg);
}

void IUser::JoinRoom(Mediator* m){
    this->room = m;
    m->JoinChat(this);
}

int main(){

    Mediator* room = new Mediator();

    IUser* user1 = new IUser();
    IUser* user2 = new IUser();
    IUser* user3 = new IUser();
    IUser* user4 = new IUser();

    user1->JoinRoom(room);
    user2->JoinRoom(room);
    user3->JoinRoom(room);
    user4->JoinRoom(room);
    

    user1->sendMsg("Hi",user2->user_id);
    user2->sendMsg("Hi there",user1->user_id);
    user1->sendMsg("How are you?",user2->user_id);
    user2->sendMsg("I am good. How about you?",user1->user_id);
    return 0;
}