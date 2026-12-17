#pragma once


#include <vector>
#include <unordered_set>
class Song;
class State;
class IPlaylist_Strategy;
class DeviceAdapter;



// Playlist Player class
class Playlist{
public:
    std::vector<Song*> songs;
    State* Playing_State ;
    State* Paused_State;
    State* current_State;

    IPlaylist_Strategy* strategy;
    std::unordered_set<Song*> song_set; // just to check the uniqueness of song in the palylist 

    Playlist();
    virtual ~Playlist() = default;
    virtual void addSong(Song* s);
    virtual void setPlayingstartegy(IPlaylist_Strategy * st);
    virtual void PlayNextSong(DeviceAdapter* adapt);
    virtual void play(DeviceAdapter* adapt);
    virtual void pause();

};


class NullPlaylist : public Playlist{
public:
    NullPlaylist();
    void addSong(Song*) override;
    void setPlayingstartegy(IPlaylist_Strategy*) override ;
    void PlayNextSong(DeviceAdapter* adapt) override;
    void play(DeviceAdapter* adapt) override ;
    void pause() override ;
};
