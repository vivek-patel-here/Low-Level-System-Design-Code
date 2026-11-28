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

Prototype Design Pattern 

- This Design pattern provides an interface with a special method called `clone method`.
- This clone method is used to return the clone of current object .
- This Method is useful in scenerios where the creating an object using constructor is expensive but cloning is easier.
- In those scenerios object is created once and then other objects are just cloned using clone method of created object.
*/


// interface
class Prototype{
public:
    virtual Prototype* clone() = 0;
    virtual void printDetails() = 0;
};


class Document : public Prototype{
private:
    string content;
    int siz;
    string ImpotantPropertySetUsingExpensiveOperation;
public:
    Document(){
        this->content = "";
        this->siz = 0;
        this->ImpotantPropertySetUsingExpensiveOperation = "";
    }

    Document(string txt){
        this->content =txt;
        this->siz = (int)this->content.size();
        this->ImpotantPropertySetUsingExpensiveOperation = "";
    }


    void SetImpProp(){
        cout<<"Doing some Expensive Operation ,\nThis Operation take 3.0536 sec. to Complete.\nProperty setted successfully\n";
        this->ImpotantPropertySetUsingExpensiveOperation = "I am Ouput of expensive Operation";
    }


    Prototype* clone() override{
        Document* clone_obj = new Document();
        clone_obj->content = this->content;
        clone_obj->siz = this->siz;
        clone_obj->ImpotantPropertySetUsingExpensiveOperation = this->ImpotantPropertySetUsingExpensiveOperation;
        return clone_obj;
    }


    void printDetails() override {
        cout<<"Document Content :"+this->content<<endl;
        cout<<"Document Size : " + to_string(this->siz)<<endl;
        cout<<"Expensive Property : " +this->ImpotantPropertySetUsingExpensiveOperation<<endl; 
    }
};




int main(){
    Document* myDoc = new Document("The world is a strange place. Somewhere, right now, a person is learning to code, another is falling in love, someone is missing their train, and someone else is staring at the ceiling wondering what to do with their life. Yet all of them are moving forward in time at exactly the same speed.");
    myDoc->SetImpProp();


    Prototype* doc_for_myFriend = myDoc->clone();
    doc_for_myFriend->printDetails();
    return 0;
}