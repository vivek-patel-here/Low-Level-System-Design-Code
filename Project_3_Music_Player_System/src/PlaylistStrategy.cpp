#include <iostream>
#include "DeviceAdapter.hpp"
#include "Playlist.hpp"
#include "PlaylistStrategy.hpp"
#include "Song.hpp"
#include "State.hpp"

using namespace std;


Sequential::Sequential(Playlist* p){
    this->it = p->songs.begin();
    this->end = p->songs.end();
}

Song* Sequential::getSong(){
    if(it!=end) return *it;
    return new NullSong();
}

void Sequential::nextSong(){
    if(it!=end) it = next(it);
}


Random::Random(Playlist* p){
    this->total_song = p->songs.size();
    this->begin = p->songs.begin();
    this->it = p->songs.begin();
    this->gen.seed(std::random_device{}());
}

Song* Random::getSong() {
    return *it;
}

void Random::nextSong(){
    uniform_int_distribution<size_t> dist(0, total_song - 1);
    it = begin;
    advance(it, dist(gen));
}



// we can have Custom Strategy as well , implemented as per the requirements . he he ....
Song* Custom::getSong(){return nullptr;}
void Custom::nextSong(){}



