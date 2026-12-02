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
#include <fstream>
using namespace std;



class DocumentElement{
public:
    virtual string render() = 0;
};

class TextElement : public DocumentElement{
private:
    string text ;    
public:
    TextElement(string s){
        this->text = s;
    }

    string render()override{
        return this->text+"\n";
    }
};

class ImageElement : public DocumentElement{
private:
    string path;
public:
    ImageElement(string pth){
        this->path = pth;
    }

    string render(){
        return "Image : " + this->path+"\n";
    }
};


class Document{
private:
    vector<DocumentElement*> docs;
public:
    void addElement(DocumentElement* el){
        docs.push_back(el);
    }

    string render(){
        string content = "";
        for(auto el : docs){
            content += el->render();
        }
        return content;
    }
};


class Persistance{
public:
    virtual void save(string content) = 0;
};

class FilePersistance:public Persistance{
public:
    void save(string content)override{
        ofstream outputFile("Persistance_file.txt");
        if(outputFile.is_open()){
            outputFile << content;
            outputFile.close();
        }else cout<<"Unable to save to File\n";
    }
};

class DBPersistance : public Persistance{
public:
    void save(string content){
        cout<<"Save to Database successfully!!!\n";
    }
};

class DocumentEditorFacade{
private:
    Document* d;
    Persistance* P;
public:
    DocumentEditorFacade(Persistance* strategy){
        this->P = strategy;
        d = new Document();
    }

    void addText(string text_content){
        DocumentElement* el = new TextElement(text_content);
        d->addElement(el); 
    }

    void addImage(string pth){
        DocumentElement* el = new ImageElement(pth);
        d->addElement(el);
    }

    void save(){
        P->save(d->render());
    }

    void render(){
        cout<<d->render()<<endl;
    }

};




int main(){
    // Client Code

    DocumentEditorFacade* wordDoc = new DocumentEditorFacade(new FilePersistance());
    wordDoc->addText("Hello World !!!");
    wordDoc->addText("I am Robin Karpin.");
    wordDoc->addText("I am from lowkeyhood world.");
    wordDoc->addText("I am magician , with fire and bone magic...");
    wordDoc->addImage("C://myfolder/image/myProfileImg");

    wordDoc->save();

    wordDoc->render();
    
}