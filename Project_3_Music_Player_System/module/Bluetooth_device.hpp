#pragma once
#include <iostream>
#include <string>
#include "Song.hpp"

class Bluetooth{
public:
    void play_via_bluetooth(Song* s){
        std::string output = "Playing Song "+ s->title+" By artist "+s->artist_name + "via Bluetooth device ᛒ.\n";
        std::cout<<"Bluetooth device is ready to pair\n";
        std::cout<<"Bluetooth device is connected to us successfully\n";
        std::cout<<output<<std::endl;
    }
};