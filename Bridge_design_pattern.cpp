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
Bridge design pattern is a structural design pattern that decouples the abstraction from its implementaion.
And it allows both abstraction and implementation to vary independently without affectign one another.

This pattern is used when we want to let the high level module and low level module grow and vary independent , 
and we want to have multiple conbination of abstration(high level module) and implementaion (low level module)
while preventing class explotion. 
*/



/*
Problem Statement

We have a car and car Engine .
Car can be sadan , mayback , SUV and later we want to add sports cars as well
Engine can be petrol , diesel , electric , and later we want to add CNG and hydrogen engine as well.

Your task is to design a loosely couple design to have all possible combination of car and engine without causing class explosion.

*/


// Implementation (Low Level Module)
class IEngine{
public:
    bool isStarted;
    virtual void StartEngine() = 0;
    virtual void StopEngine() = 0;
};

// Concrete implementation
class PetrolEngine : public IEngine{
public:
    PetrolEngine(){
        this->isStarted = false;
    }

    void StartEngine() override{
        this->isStarted = true;
        cout<<"Petrol Engine has started \n";
    }

    void StopEngine() override{
        this->isStarted = false;
        cout<<"Petrol Engine has stopped \n";
    }
};
 
class DieselEngine : public IEngine{
public:
    DieselEngine(){
        this->isStarted = false;
    }

    void StartEngine() override{
        this->isStarted = true;
        cout<<"Diesel Engine has started \n";
    }

    void StopEngine() override{
        this->isStarted = false;
        cout<<"Diesel Engine has stopped \n";
    }
};

class ElectricEngine : public IEngine{
public:
    ElectricEngine(){
        this->isStarted = false;
    }

    void StartEngine() override{
        this->isStarted = true;
        cout<<"Electric Engine has started \n";
    }

    void StopEngine() override{
        this->isStarted = false;
        cout<<"Electric Engine has stopped \n";
    }
};



// Abstraction (High level Module)
class ICAR{
protected:
    IEngine* engine;
    int speed;
public:
    virtual void StartCar() = 0;
    virtual void StopCar() = 0;
    virtual void accelerate() = 0;
    virtual void brake() = 0; 
};



// Concrete abstraction
class Sadan : public ICAR{
public:
    Sadan(IEngine* ngn){
        this->engine = ngn;
        this->speed = 0;
    }

    void StartCar()override{
        this->engine->StartEngine();
        cout<<"Sadan Car has started.\n";
    }

    void StopCar()override{
        this->speed = 0;
        this->engine->StopEngine();
        cout<<"Sadan Car has stopped.\n";
    }

    void accelerate()override{
        if(this->engine->isStarted){
            this->speed += 10;
        }
        cout<<"Sadan Car has increased its speed.\n";
    }

    void brake()override{
        if(this->engine->isStarted && this->speed >= 10 ){
            this->speed -= 10;
        }
        cout<<"Sadan Car has decreased its speed.\n";
    }
};

class SUV : public ICAR{
public:
    SUV(IEngine* ngn){
        this->engine = ngn;
        this->speed = 0;
    }

    void StartCar()override{
        this->engine->StartEngine();
        cout<<"SUV Car has started.\n";
    }

    void StopCar()override{
        this->speed = 0;
        this->engine->StopEngine();
        cout<<"SUV Car has stopped.\n";
    }

    void accelerate()override{
        if(this->engine->isStarted){
            this->speed += 10;
        }
        cout<<"SUV Car has increased its speed.\n";
    }

    void brake()override{
        if(this->engine->isStarted && this->speed >= 10){
            this->speed -= 10;
        }
        cout<<"SUV Car has decreased its speed.\n";
    }
};

class Mayback : public ICAR{
public:
    Mayback(IEngine* ngn){
        this->engine = ngn;
        this->speed = 0;
    }

    void StartCar()override{
        this->engine->StartEngine();
        cout<<"Mayback Car has started.\n";
    }

    void StopCar()override{
        this->speed = 0;
        this->engine->StopEngine();
        cout<<"Mayback Car has stopped.\n";
    }

    void accelerate()override{
        if(this->engine->isStarted){
            this->speed += 10;
        }
        cout<<"Mayback Car has increased its speed.\n";
    }

    void brake()override{
        if(this->engine->isStarted && this->speed >= 10){
            this->speed -= 10;
        }
        cout<<"Mayback Car has decreased its speed.\n";
    }
};



// In Future : We can add more engine and car in the following manner

class CNGEngine : public IEngine{
public:
    CNGEngine(){
        this->isStarted = false;
    }

    void StartEngine() override{
        this->isStarted = true;
        cout<<"CNG Engine has started \n";
    }

    void StopEngine() override{
        this->isStarted = false;
        cout<<"CNG Engine has stopped \n";
    }
};

class Sports : public ICAR{
public:
    Sports(IEngine* ngn){
        this->engine = ngn;
        this->speed = 0;
    }

    void StartCar() override{
        this->engine->StartEngine();
        cout<<"Sports Car has started.\n";
    }

    void StopCar() override{
        this->speed = 0;
        this->engine->StopEngine();
        cout<<"Sports Car has stopped.\n";
    }

    void accelerate() override{
        if(this->engine->isStarted){
            this->speed += 10;
        }
        cout<<"Sports Car has increased its speed.\n";
    }

    void brake() override{
        if(this->engine->isStarted && this->speed >= 10){
            this->speed -= 10;
        }
        cout<<"Sports Car has decreased its speed.\n";
    }
};

int main(){
    // sadan with petrol
    ICAR* mycar1 = new Sadan(new PetrolEngine());
    mycar1->StartCar();



    // mayback with electric engine 
    ICAR* mycar2 = new Mayback(new ElectricEngine());
    mycar2->StartCar();


    // In this way we can have many as many as combination we want.

   

    return 0;
}
