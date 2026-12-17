#pragma once
#include <iostream>
#include <string>
#include "Song.hpp"

class Headphone{
public:
    void play_via_headphone(Song* s){

        std::string output = "Playing Song "+ s->title+" By artist "+s->artist_name + "via headphone 🎧.\n";
        std::cout<<"Headphone is ready to connect\n";
        std::cout<<"Headphone is connected to us successfully\n";
        std::cout<<output<<std::endl;
    }
};