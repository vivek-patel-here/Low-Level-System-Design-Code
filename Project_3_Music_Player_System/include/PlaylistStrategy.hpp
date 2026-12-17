#pragma once

#include <vector>
#include <random>


class Song;
class Playlist;


class IPlaylist_Strategy{
public:
    std::vector<Song *>::iterator it; // points to current song
    virtual Song* getSong() = 0;
    virtual void nextSong() = 0;
};

class Sequential : public IPlaylist_Strategy{
private:
    std::vector<Song *>::iterator end;

public: 
    Sequential(Playlist* p);
    Song* getSong() override;
    void nextSong() override;
};

class Random : public IPlaylist_Strategy{
private:
    std::size_t total_song;
    std::vector<Song*>::iterator begin;
    std::mt19937 gen;
public:
    Random(Playlist* p);
    Song* getSong() override;
    void nextSong() override;
};


// we can have Custom Strategy as well , implemented as per the requirements . he he ....
class Custom : public IPlaylist_Strategy{
public:
    Song* getSong() override;
    void nextSong() override;
};


