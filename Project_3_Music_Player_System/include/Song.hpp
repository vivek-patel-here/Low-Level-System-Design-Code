#pragma once
#include <string>

class Song{
public:
    std::string title;
    std::string artist_name;
    std::string production;
    
    Song(std::string title,std::string artist_name,std::string production){
        this->title = title;
        this->artist_name = artist_name;
        this->production = production;
    }
};


class NullSong : public Song{
public:
    NullSong() : Song("", "", "") {}
};
