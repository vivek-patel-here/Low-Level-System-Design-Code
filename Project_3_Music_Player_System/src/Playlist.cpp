#include <iostream>
#include "DeviceAdapter.hpp"
#include "Playlist.hpp"
#include "PlaylistStrategy.hpp"
#include "Song.hpp"
#include "State.hpp"

using namespace std;


// Playlist Player class
Playlist::Playlist(){
    this->Playing_State = new PlayingState();
    this->Paused_State = new PausedState();
    this->current_State = new ReadyState();
    this->strategy = new Sequential(this); // By default the sequential ....
}


void Playlist::addSong(Song* s){
    if (!song_set.insert(s).second) return;
    songs.push_back(s);
}

void Playlist::setPlayingstartegy(IPlaylist_Strategy * st){
    this->strategy = st;
}

void Playlist::PlayNextSong(DeviceAdapter* adapt){
    this->strategy->nextSong();
    this->play(adapt);
}

void Playlist::play(DeviceAdapter* adapt){
    this->current_State = this->current_State->play(this,this->strategy->getSong(),adapt);
}

void Playlist::pause(){
    this->current_State = this->current_State->pause(this);
}



// NullPlaylist class

NullPlaylist::NullPlaylist(){
    this->Playing_State = nullptr;
    this->Paused_State = nullptr;
    this->current_State = nullptr;
    this->strategy = nullptr; 
}


void NullPlaylist::addSong(Song* s){
    cout << "Warning: this operation can't be performed because the playlist does not exist or is not initialized.\n";
}

void NullPlaylist::setPlayingstartegy(IPlaylist_Strategy* p){
    cout << "Warning: this operation can't be performed because the playlist does not exist or is not initialized.\n";
}

void NullPlaylist::PlayNextSong(DeviceAdapter* adapt){
    cout << "Warning: this operation can't be performed because the playlist does not exist or is not initialized.\n";
}

void NullPlaylist::play(DeviceAdapter* adapt){
    cout << "Warning: this operation can't be performed because the playlist does not exist or is not initialized.\n";
}

void NullPlaylist::pause(){
    cout << "Warning: this operation can't be performed because the playlist does not exist or is not initialized.\n";
}

