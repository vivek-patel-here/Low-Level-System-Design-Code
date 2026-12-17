#pragma once

class DeviceAdapter;
class Song;
class Playlist;

class State{
public:
    virtual State* play(Playlist* p, Song* s, DeviceAdapter* adapt) = 0;
    virtual State* pause(Playlist* p) = 0; 
};

class ReadyState : public State{
public:
    State* play(Playlist* p, Song* s, DeviceAdapter* adapt) override;
    State* pause(Playlist* p) override ;
};

class PlayingState:public State{
public:
    State* play(Playlist* p, Song* s, DeviceAdapter* adapt) override ;
    State* pause(Playlist* p) override ;
};

class PausedState:public State{
public:
    State* play(Playlist* p, Song* s, DeviceAdapter* adapt) override ;
    State* pause(Playlist* p) override ;
};


