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

Using Constructor of creating an object which so many option feild is totally mess and can lead to class explosion.
Builder Design Pattern is used to make creation logic much more easier and cleaner.
It allows user to set object properties one by one using chaining techinique which makes it lot readable and understandable.

Type Builder Pattern: 
Simple Builder Pattern  - most used
Direct Builder Pattern - Just provide some template class with presetted properties
Step Builder Pattern  - used when proprties needs to be setted in a specific order.

*/


/*
Problem statement
You are developing a user registration system.

A User object contains the following fields:
- Name (required)
- Email (required)
- Age (optional)
- Phone Number (optional)
- Address (optional)
- Profile Picture URL (optional)
The problem is that users can provide different combinations of optional fields.

*/


class User{
private:
    string name;
    string email;
    int age;
    string phNum;
    string address;
    string profileUrl;
    User(){
        this->name="";
        this->email="";
        this->age = -1;
        this->phNum = "";
        this->address = "";
        this->profileUrl = "";
    }
public:
    friend class Builder;
    void printDetails(){
        cout << "Name: " << name << '\n'
             << "Email: " << email << '\n';
        if (age != -1) cout << "Age: " << age << '\n';
        if (!phNum.empty()) cout << "Phone Number: " << phNum << '\n';
        if (!address.empty()) cout << "Address: " << address << '\n';
        if (!profileUrl.empty()) cout << "Profile Picture URL: " << profileUrl << '\n';
    }
};


class Builder{
private:
    User* instance;
public:
    Builder(string nm,string eml){
        this->instance = new User();
        this->instance->name = nm;
        this->instance->email = eml;
    }

    Builder& setAge(int age){
        this->instance->age = age;
        return *this;
    }

    Builder& setPhone_number(string phn){
        this->instance->phNum = phn;
        return *this;
    }


    Builder& setAddress(string address){
        this->instance->address = address;
        return *this; 
    }


    Builder& setProfile(string url){
        this->instance->profileUrl = url;
        return *this;
    }

    User* Build(){
        if(this->instance->name=="" || this->instance->email=="") throw "Name and Email is Required";
        return this->instance;
    }
};




int main(){
    User* newUser =  Builder("Vivek","Vivek123@gmail.com")
    .setAge(23)
    .setAddress("A - 123, Jane Street, XYZ Town, New Your, USA - 240XX")
    .Build();
    newUser->printDetails();
    return 0;
}
