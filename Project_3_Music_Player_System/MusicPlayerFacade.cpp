#include <iostream>
#include "DeviceAdapter.hpp"
#include "Playlist.hpp"
#include "PlaylistStrategy.hpp"
#include "Song.hpp"
#include "State.hpp"

using namespace std;

class MusicPlayer{
private:
    Playlist* p;
    DeviceAdapter* device;

public:
    MusicPlayer(){
        this->p = new NullPlaylist(); // Null Object pattern
        this->device = new SpeakerAdapter(); // Default Builtin Speakers / wired Speaker
    }


    void PlaySong(Song* s){
        this->device->play(s);
    };

    void createPlayList(){
        this->p = new Playlist();
        cout<<"Playlist has been created successfully\n";
    }

    void add_song_to_playlist(Song* s){
        this->p->addSong(s);
    }

    void setPlayingStrategy(IPlaylist_Strategy* s){
        this->p->setPlayingstartegy(s);
    }

    void setOutputDevice(DeviceAdapter* d){
        this->device= d;
    }

    void play_Playlist(){
        //logic to play entire playlist
        this->p->play(this->device);
    }

    void pause_player(){
        this->p->pause();
    }
};

