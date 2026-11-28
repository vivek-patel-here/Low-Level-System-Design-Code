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
Proxy Design Pattern 

This design pattern is used when we do not want any high level module to 
directly assess any low level vulnerable resource.

This design pattern is main used to provide a proxy before accessing the actual resource Module. 
*/


/*
Problem Statement:

Design a Access Control System 
- Authorised access of resource
- Lazy Loading of resource
- Checking user permission before providing access
*/





// common interface
class IStorage{
public:
    virtual string getData(int idx) = 0;
    virtual void updateData(int idx,string info) = 0;
    virtual void DeleteData(int idx) = 0;
    virtual void writeData(string info) = 0;
};


// actual Resource
class CentralStorage : public IStorage{
private:
    vector<string> content;
public:

    string getData(int idx)override{
        if(idx < content.size()){
            return content[idx];
        }
        return "Invalid index\n";
    }


    void updateData(int idx,string info)override{
        if(idx < content.size()){
            content[idx]  = info;
            cout<<"Updated Successfully...\n";
        }
        cout<<"Invalid index\n";
    }


    void DeleteData(int idx)override{
        if(idx < content.size()){
            content[idx]  = "No Data";
            cout<<"Deleted Successfully...\n";
        }
        cout<<"Invalid index\n";
    }


    void writeData(string info)override{
            content.push_back(info);
            cout<<"Write Successfully...\n";
    }
};


// proxy Layer
class ProxyStorage : public IStorage{
private:
    IStorage* instance;
public:
    ProxyStorage(){
        IStorage* storage = nullptr;
    }

    string getData(int idx)override{
        if(instance == nullptr){
            instance = new CentralStorage();
        }
        cout<<"Checking User permissions...\n";
        cout<<"locating resouce\n";
        return instance->getData(idx);
    }


    void updateData(int idx,string info)override{
        if(instance == nullptr){
            instance = new CentralStorage();
        }
        cout<<"Checking User permissions...\n";
        cout<<"locating resouce\n";
        instance->updateData(idx,info);
    }


    void DeleteData(int idx)override{
        if(instance == nullptr){
            instance = new CentralStorage();
        }
        cout<<"Checking User permissions...\n";
        cout<<"locating resouce\n";
        instance->DeleteData(idx);
    }


    void writeData(string info)override{
        if(instance == nullptr){
            instance = new CentralStorage();
        }
        cout<<"Checking User permissions...\n";
        cout<<"locating resouce\n";
        instance->writeData(info);
    }
};




int main(){

    // Client Code
    IStorage* proxy_layer = new ProxyStorage();

    proxy_layer->writeData("Alice Johnson");
    proxy_layer->writeData("Order #4821");
    proxy_layer->writeData("Temperature: 24 C");
    proxy_layer->writeData("Status: active");
    proxy_layer->writeData("Inventory: 137 units");

    proxy_layer->DeleteData(2);
    proxy_layer->DeleteData(3);

    proxy_layer->updateData(2,"Hello world");


    cout<<proxy_layer->getData(1);
    cout<<proxy_layer->getData(2);
    cout<<proxy_layer->getData(3);
    cout<<proxy_layer->getData(4);
    

    return 0;
}
