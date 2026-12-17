#pragma once
class Song;
class Bluetooth;
class WiredSpeaker;
class Headphone;


// Interface
class DeviceAdapter{
public:
    virtual void play(Song* s) = 0;
};


// concrete classes
class BluetoothAdapter : public DeviceAdapter{
private:
    Bluetooth *bt;
public:
    BluetoothAdapter();
    void play(Song* s) override;
};

class SpeakerAdapter : public DeviceAdapter{
private:
    WiredSpeaker *speaker;
public:
    SpeakerAdapter();
    void play(Song* s) override;
};

class HeadphoneAdapter : public DeviceAdapter{
private:
    Headphone *headphone;
public:
    HeadphoneAdapter();
    void play(Song* s)override;
};


