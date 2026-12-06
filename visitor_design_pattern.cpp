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
Visitor Design Pattern 

It allows to add new Operation to existing classes without changing their structure.
Seperates Operation from the object is operates.
*/

/*
requirements :
- You are given with the file for fixed type (only 3 types): TextFile , Imagefile , Videofiles
- But there are so many changing requirements introduced 
- Introducing new methods to each class is kinda difficult , so your task is to design a 
system that can fulfill this requirments .
*/

class TextFile;
class ImageFile;
class VideoFile;

// Common Method Visitor Interface
class IVisitor{
public:
    virtual void visit(TextFile* tf) = 0;
    virtual void visit(ImageFile* imgf) = 0;
    virtual void visit(VideoFile* vf) = 0;
    virtual ~IVisitor() = default;
};


// File and its Type
class File{
private:
    string filename;
public: 
    File(string &fn){
        this->filename = fn;
    }

    string getFN(){
        return this->filename;
    }

    virtual void accept(IVisitor* v) = 0;
    virtual void detail() = 0;
};

class TextFile : public File{
private:
    string content;
public:
    TextFile(string filename,string content) : File(filename){
        this->content = content;
    }

    void accept(IVisitor*v)override{
        v->visit(this);
    }

    void detail()override{
        cout<<"TextFile : " + this->getFN() + "\nContent : "+this->content; 
    }

    string getContent(){
        return this->content;
    }
};

class ImageFile : public File{
private:
    string path;
public:
    ImageFile(string filename,string pth) : File(filename){
        this->path = pth;
    }

    void accept(IVisitor*v)override{
        v->visit(this);
    }

    void detail()override{
        cout<<"ImageFile : " + this->getFN() + "\nPath : "+this->path; 
    }

    string getPath(){
        return this->path;
    }
};

class VideoFile : public File{
private:
    string path;
public:
    VideoFile(string fn,string path):File(fn){
        this->path=path;
    }

    void accept(IVisitor* v) override{
        v->visit(this);
    }

    void detail()override{
        cout<<"VideoFile : " + this->getFN() + "\nPath : "+this->path; 
    }

    string getPath(){
        return this->path;
    }
};


// Method Visitors

class Calc_Size : public IVisitor{
public:
    void visit(TextFile* tf) override{
        cout<<"Calculating Size of TextFile\n";
    }
    void visit(ImageFile* imgf) override{
        cout<<"Calculating Size of ImageFile\n";

    }
    void visit(VideoFile* vf) override{
        cout<<"Calculating Size of VideoFile\n";

    }
};

class Compress : public IVisitor{
public:
    void visit(TextFile* tf) override {
        cout<<"Compressing TextFile\n";
    }

    void visit(ImageFile* imgf) override {
        cout<<"Compressing ImageFile\n";
    }

    void visit(VideoFile* vf) override {
        cout<<"Compressing VideoFile\n";
    }
};

class ScanForVirus : public IVisitor{
public:
    void visit(TextFile* tf) override{
        cout<<"Scanning TextFile for Virus\n";
    }
    void visit(ImageFile* imgf) override{
        cout<<"Scanning ImageFile for Virus\n";
    }
    void visit(VideoFile* vf) override{
        cout<<"Scanning VideoFile for Virus\n";
    }
};


int main(){
    // Client Code


    // files 
    TextFile* f1 = new TextFile("myfile.txt","Hello world");
    ImageFile* img1 = new ImageFile("myfile.jpeg","C:/User/Desktop/myFolder/myfile.jpeg");
    VideoFile* vid1 = new VideoFile("music.mp4","C:/User/Desktop/myFolder/music.mp4");


    Calc_Size* clac_sz = new Calc_Size();
    Compress* compress = new Compress();
    ScanForVirus* scan4Virus = new ScanForVirus();

    f1->accept(clac_sz);
    f1->accept(compress);
    f1->accept(scan4Virus);


    img1->accept(clac_sz);
    img1->accept(compress);
    img1->accept(scan4Virus);

    vid1->accept(clac_sz);
    vid1->accept(compress);
    vid1->accept(scan4Virus);
    return 0;
}