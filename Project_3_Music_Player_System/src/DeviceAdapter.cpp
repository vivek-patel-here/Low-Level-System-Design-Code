#include "DeviceAdapter.hpp"
#include "Playlist.hpp"
#include "PlaylistStrategy.hpp"
#include "Song.hpp"


#include "Bluetooth_device.hpp"
#include "Headphone_device.hpp"
#include "Speaker_device.hpp"

using namespace std;

BluetoothAdapter::BluetoothAdapter(){
    this->bt = new Bluetooth();
}

void BluetoothAdapter::play(Song* s){
    this->bt->play_via_bluetooth(s);
}



SpeakerAdapter:: SpeakerAdapter(){
    this->speaker = new WiredSpeaker();
}

void SpeakerAdapter::play(Song* s){
    this->speaker->play_via_wired_speaker(s);
}

     

HeadphoneAdapter::HeadphoneAdapter(){
    this->headphone = new Headphone();
}

void HeadphoneAdapter::play(Song* s){
    this->headphone->play_via_headphone(s);
}



