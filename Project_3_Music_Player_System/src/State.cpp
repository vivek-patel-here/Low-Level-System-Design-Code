#include <iostream>
#include "DeviceAdapter.hpp"
#include "Playlist.hpp"
#include "PlaylistStrategy.hpp"
#include "Song.hpp"
#include "State.hpp"

using namespace std;



// Ready State
State* ReadyState::play(Playlist* p, Song* s, DeviceAdapter* adapt){
    cout << "Starting Playlist , Playing the first song..." << endl;
    adapt->play(s);
    return p->Playing_State;
}
State* ReadyState::pause(Playlist* p){
    cout << "Playlist has not started yet..." << endl;
    return p->current_State;
};


// Playing State
State* PlayingState::play(Playlist* p, Song* s, DeviceAdapter* adapt){
    cout << "Playlist is Playing ..." << endl;
    adapt->play(s);
    return p->Playing_State;
}
State* PlayingState::pause(Playlist* p){
    cout << "Playlist is Paused..." << endl;
    return p->Paused_State;
}



// Paused State
State* PausedState::play(Playlist* p, Song* s, DeviceAdapter* adapt){
    cout << "Playlist is Playing ..." << endl;
    adapt->play(s);
    return p->Playing_State;
}
State* PausedState::pause(Playlist* p){
    cout << "Playlist is Paused ..." << endl;
    return p->Paused_State;
}



