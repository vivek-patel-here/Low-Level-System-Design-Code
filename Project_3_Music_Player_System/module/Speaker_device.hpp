#pragma once
#include <iostream>
#include <string>
#include "Song.hpp"

class WiredSpeaker{
public:
    void play_via_wired_speaker(Song* s){

        std::string output = "Playing Song "+ s->title+" By artist "+s->artist_name + "via wired speaker 🔊.\n";
        std::cout<<"Wired speaker is ready to connect\n";
        std::cout<<"Wired speaker is connected to us successfully\n";
        std::cout<<output<<std::endl;
    }
};