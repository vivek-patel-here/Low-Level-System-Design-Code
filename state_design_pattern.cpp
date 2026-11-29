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
State Design Pattern 

This design Pattern is used  in the scenerios where the problem can be expressed in terms of state.
Action is performed on the state bringing the subject into another state.
*/


/*
Problem : Designing a Traffic Light System
*/






class Traffic;
class LightState;
class RedLightState ;
class GreenLightState ;
class YellowLightState ;


class LightState{
public:
    virtual LightState* nextState(Traffic* Light) = 0;
    virtual void printAction() = 0;
};





class RedLightState : public LightState{
public:
    LightState* nextState(Traffic* Light)override;
    void printAction()override{
        cout<<"Red Light :: Stop"<<endl;
    }
};


class GreenLightState : public LightState{
public:
    LightState* nextState(Traffic* Light)override;

    void printAction()override{
        cout<<"Green Light :: Go"<<endl;
    }
};



class YellowLightState : public LightState{
public:
    LightState* nextState(Traffic* Light)override;

    void printAction()override{
        cout<<"Yellow Light :: Slow Down"<<endl;
    }
};


class Traffic{
public:
    LightState* Red_light;
    LightState* Green_light;
    LightState* Yellow_light;
    LightState* current_state;

    Traffic(){
        Red_light = new RedLightState();
        Green_light = new GreenLightState();
        Yellow_light = new YellowLightState();

        current_state = Red_light;
    }


    void NextStep(){
        current_state = current_state->nextState(this);
        current_state->printAction();
    }
};


LightState* YellowLightState::nextState(Traffic* Light){
    return Light->Red_light;
}

LightState* GreenLightState::nextState(Traffic* Light){
    return Light->Yellow_light;
}

LightState* RedLightState::nextState(Traffic* Light){
    return Light->Green_light;
}

int main(){

    Traffic* roadLight = new Traffic();
    roadLight->NextStep();
    roadLight->NextStep();
    roadLight->NextStep();
    roadLight->NextStep();
    roadLight->NextStep();
    roadLight->NextStep();
    roadLight->NextStep();

    return 0;
}