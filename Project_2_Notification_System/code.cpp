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
#include <set>
#include <ctime>
#include <fstream>
using namespace std;


// Notification Interface
class INotification{
public:
    virtual string getContent() = 0;
};

// Types of Notification. : Alert , Reminder , Promotional

class Alert : public INotification{
private:
    string content;
public:
    Alert(string msg){
        this->content = msg;
    }

    string getContent() override {
        return "Alert !!! \n" + this->content;
    }
};

class Reminder : public INotification{
private:
    string content;
public:
    Reminder(string msg){
        this->content = msg;
    }

    string getContent() override {
        return "Reminder !!! \n" + this->content;
    }
};

class Promotional : public INotification{
    private:
    string content;
public:
    Promotional(string msg){
        this->content = msg;
    }

    string getContent() override {
        return "Promotional Mail !!! \n" + this->content;
    }
};


// Notification Decorator to Decorate 
class NotificationDecorator : public INotification{
public:
    INotification* notification;
};

class TimeStamp : public NotificationDecorator{
public:
    TimeStamp(INotification* n){
        this->notification = n;
    }

    string getContent(){
        time_t now = time(nullptr);
        string currTime = ctime(&now);
        return this->notification->getContent() + "\n\t\t\t\t Time : "+ currTime;
    }
};

class CompanySignature : public NotificationDecorator{
private:
    string signature;
    string brand_name;
public:
    CompanySignature(INotification * n,string brand_name,string signature){
        this->notification = n;
        this->signature = signature;
        this->brand_name = brand_name;
    }

    string getContent(){
        return "Greeting from  " + brand_name +"\n" + this->notification->getContent() + "\nRegrads,\n" +this->signature+"\n";
    }
};

class NotificationObservable;

// Notification Observer
class IObserver{
    public:
    NotificationObservable * observable;
    virtual void notify(string content) = 0;
    virtual void setObservable(NotificationObservable* observable) = 0;
};

// Singleton Logger
class Logger : public IObserver{
private:
    static Logger* logger;
    string filename;
    Logger(){
        this->filename = "Logs.txt";
    }

public:

    static Logger* getInstance(){
        if(logger==nullptr){
            logger = new Logger();
        }
        return logger;
    }
    
    void notify(string content){
        ofstream file(this->filename);
        if(file.is_open()){
            file<<content;
            file.close();
        }else cout<<"Logging failed!!\n";
    }

    void setObservable(NotificationObservable* observable){
        this->observable = observable;
    }
};
Logger* Logger::logger = nullptr;


// Notification strategy
class NotificationStrategy{
public:
    virtual void sendNotification(string content) = 0;
};


class EmailStrategy : public NotificationStrategy{
public:
    void sendNotification(string content)override{
        cout<<"Received an Email Notification\n" +content;
    }
};

class SMS_Strategy : public NotificationStrategy{
public:
    void sendNotification(string content)override{
        cout<<"Received an SMS Notification\n" +content;
    }
};

class PushStrategy : public NotificationStrategy{
public:
    void sendNotification(string content)override{
        cout<<"Received an Push Notification\n" +content;
    }
};


// Notification Engine
class NotificationEngine : public IObserver{
private:
    NotificationStrategy* channel;
public:
    NotificationEngine(NotificationStrategy* channel){
        this->channel = channel;
    }

    void notify(string content) override{
        this->channel->sendNotification(content);
    };
    void setObservable(NotificationObservable* observable)override{
        this->observable = observable;
    }
};


// Notification Observarable
class NotificationObservable{
private:
    INotification* notification;
    vector<IObserver*> subscriber;
public:
    void addObserver(IObserver* observer){
        this->subscriber.push_back(observer);
    };
    void setNotification(INotification* n){
        this->notification = n;
    };

    void NotifyAll(){
        for(auto el : subscriber){
            el->notify(notification->getContent());
        }
    }
};


// Singleton Notification Facade
class NotificationFacade{
private:
    vector<INotification*> notifications;
    NotificationObservable * obs;
    static NotificationFacade* instance;
    NotificationFacade(){
        this->obs = new NotificationObservable();
        obs->addObserver(Logger::getInstance()); // default System Logger
    }
public:

    static NotificationFacade* getInstance(){
        if(instance==nullptr){
            instance = new NotificationFacade();
        }
        return instance;
    }

    void sendNotification(INotification* n){
        this->notifications.push_back(n);
        this->obs->setNotification(n);
        this->obs->NotifyAll();
    }

    void addObserver(IObserver* obr){
        this->obs->addObserver(obr);
    }
};

NotificationFacade* NotificationFacade::instance = nullptr;

int main(){

    // Client code

    // Plug and play Service
    NotificationFacade* service = NotificationFacade::getInstance();
    
    // Few Users
    IObserver* user1 = new NotificationEngine(new SMS_Strategy());
    IObserver* user2 = new NotificationEngine(new PushStrategy());
    IObserver* user3 = new NotificationEngine(new EmailStrategy());

    // Subscribing the service by users ...
    service->addObserver(user1);
    service->addObserver(user2);
    service->addObserver(user3);

    // Sending a Notification
    service->sendNotification(new CompanySignature(new TimeStamp(new Alert("This is an Important notification message for all user.\nRadhe Radhe\n")),"Vivek Corporations","vikubro@2026"));
    
    return 0;
}