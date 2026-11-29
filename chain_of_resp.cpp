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
Chain of Responsible Design principle
This design principle delegates the task to its next resolver , 
if current resolve it not able to solve the problem.
*/

/*
Problem  Statement : Designing a customer care service
*/


class Customer_support_system{
public:
    Customer_support_system* nextResolver;
    virtual void resolveIssue(string issue) = 0;

    void setNext(Customer_support_system* nxt){
        this->nextResolver = nxt;
    }
};

class Level1 : public Customer_support_system{
public:
    void resolveIssue(string issue) override{
        if(issue=="password Change" || issue == "account related Issue"){
            cout<<"Issue is resolved By Level 1\n";
            return;
        }
        if(nextResolver!=nullptr) nextResolver->resolveIssue(issue); // else pass it to next resolver
    }
};

class Level2 :public Customer_support_system{
public:
    void resolveIssue(string issue) override{
        if(issue == "Software Bug" || issue=="Connectivity Problem"){
            cout<<"Issue is resolve by level 2\n";
            return ;
        }
        nextResolver->resolveIssue(issue);
    }
};

class Level3 :public Customer_support_system{
public:
    void resolveIssue(string issue) override{
        if(issue == "Server failure" || issue=="Critical System Errors"){
            cout<<"Issue is resolve by level 3"<<endl;
            return ;
        }
        cout<<"Error!! :: Issue Cannot be resolved by of teh resolver"<<endl;
    }
};


int main(){
    Customer_support_system* l1 = new Level1();
    Customer_support_system* l2 = new Level2();
    Customer_support_system* l3 = new Level3();

    l1->setNext(l2);
    l2->setNext(l3);


    string issue = "Server failure";
    l1->resolveIssue(issue);


    

    return 0;
}