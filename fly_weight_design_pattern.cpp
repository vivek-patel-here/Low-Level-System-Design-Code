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
Fly weight Design Pattern 

The Flyweight Design Pattern is a structural design pattern used to 
reduce memory usage by sharing common object data among multiple objects. 
It is especially useful when an application needs to create a large number of
similar objects.
By reusing existing objects, it improves performance and memory efficiency.

This pattern divides the common object data into 
three parts --- intrinsic and extrinsic properties

and a factory method storing that store unique flyweights.

and each instance of extrinc context consist of the intrinsic flywieght.
*/

/*
Problem Statement 

Design a game Object Tree , 
as a developer your task is to design it efficiently so that it use less memory.
*/

// Intrinsic Flyweight
class Tree_Flyweight{
private:
    string mesh;
    string Geometry;
    string texture;
public:
    Tree_Flyweight(string m,string g,string t){
        this->mesh = m;
        this->Geometry = g;
        this->texture = t;
    }

    void printDetails(){
        if(!mesh.empty()) cout<<"Tree has mesh material : " + this->mesh<<endl;
        if(!Geometry.empty()) cout<<"Tree has Geometry : " + this->Geometry<<endl;
        if(!texture.empty()) cout<<"Tree has texture : " + this->texture<<endl;
    }

};


// Common flyweight Factory
class FlyweightFactory{
public:
    static unordered_map<string,Tree_Flyweight*> hash_map; 

    static Tree_Flyweight* getFlyweight(string mesh,string geometry,string texture){
        string key = mesh + " | " + geometry + " | " + texture;

        if(FlyweightFactory::hash_map.find(key)==FlyweightFactory::hash_map.end()){
            FlyweightFactory::hash_map[key] = new Tree_Flyweight(mesh,geometry,texture);
        }

        return FlyweightFactory::hash_map[key];
    }
};

unordered_map<string,Tree_Flyweight*> FlyweightFactory::hash_map;


// External context
class Tree_externalContext{
private:
    Tree_Flyweight* intrinsic_prop;
    int x_pos;
    int y_pos;
    int ht_tree;
public:
    Tree_externalContext(string m,string g,string t,int x,int y,int ht){
        this->intrinsic_prop = FlyweightFactory::getFlyweight(m,g,t);
        this->x_pos = x;
        this->y_pos = y;
        this->ht_tree = ht;
    }


    void printDetail(){
        intrinsic_prop->printDetails();
        cout<<"Tree is located at (" + to_string(this->x_pos)+","+to_string(this->y_pos)+")."<<endl;
        cout<<"Tree has height : " + to_string(this->ht_tree)<<endl;
    }

};

int main(){
    Tree_externalContext* tree1 = new Tree_externalContext("standardMesh","Tree_shape_geometry","texture",23,64,98);
    Tree_externalContext* tree2 = new Tree_externalContext("standardMesh","Tree_shape_geometry","texture",23,56,98);
    Tree_externalContext* tree3 = new Tree_externalContext("standardMesh","Tree_shape_geometry","texture",64,64,98);
    Tree_externalContext* tree4 = new Tree_externalContext("standardMesh","Tree_shape_geometry","texture",23,64,90);
    tree1->printDetail();
    tree2->printDetail();
    tree3->printDetail();
    tree4->printDetail();
    return 0;
}