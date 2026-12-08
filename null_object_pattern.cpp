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
Null Object pattern

The Null Object Pattern is a behavioral design pattern that eliminates
the need for null reference checks by providing a substitutable alternative 
that performs no action (or neutral behavior). ⁠ Instead of returning null when 
an object is absent, the pattern returns an instance of a concrete class that 
implements the expected interface but does nothing when methods are called

*/

class Abstract{
public:
    virtual void method1() = 0;
    virtual void method2() = 0;
    virtual void method3() = 0;
    virtual void method4() = 0;
};

class ConcreteClass : public Abstract{
public:
    void method1()override{
        cout<<"I am Concrete class Method 1.\n";
    }
    void method2()override{
        cout<<"I am Concrete class Method 2.\n";
    }
    void method3()override{
        cout<<"I am Concrete class Method 3.\n";
    }
    void method4()override{
        cout<<"I am Concrete class Method 4.\n";
    } 
};

class NullClass : public Abstract {
public:
    void method1()override{}
    void method2()override{}
    void method3()override{}
    void method4()override{} 
};

class Client{
public:
    Abstract* abs;

    Client(Abstract* abs){
        this->abs = abs;
    }

    void execute_method(){
        abs->method1();
        abs->method2();
        abs->method3();
        abs->method4();
    }
};

int main(){

    ConcreteClass* c = new ConcreteClass();
    NullClass* n = new NullClass();

    cout<<"User with Concrete Object \n";
    Client* user1 = new Client(c);
    user1->execute_method();

    cout<<"User with Null Object  \n";
    Client* user2 = new Client(n);
    user2->execute_method();
    
    return 0;
}