#include <iostream>
#include "MusicPlayerFacade.cpp"

using namespace std;


int main(){

   Song* song1 = new Song("Ae dil hai Mushkil"," Arjit Singh" ," T-Seris");
   Song* song2 = new Song("Tum Hi Ho", "Arijit Singh", "T-Series");
   Song* song3 = new Song("Kesariya", "Arijit Singh", "Sony Music India");
   Song* song4 = new Song("Apna Bana Le", "Arijit Singh", "T-Series");
   Song* song5 = new Song("Chaleya", "Arijit Singh", "T-Series");
   Song* song6 = new Song("Heeriye", "Jasleen Royal", "Warner Music India");
   Song* song7 = new Song("Param Sundari", "Shreya Ghoshal", "Sony Music India");


   MusicPlayer* musicPlayer = new MusicPlayer();

   musicPlayer->createPlayList();
   musicPlayer->add_song_to_playlist(song1);
   musicPlayer->add_song_to_playlist(song2);
   musicPlayer->add_song_to_playlist(song3);
   musicPlayer->add_song_to_playlist(song4);
   musicPlayer->add_song_to_playlist(song5);
   musicPlayer->add_song_to_playlist(song6);
   musicPlayer->add_song_to_playlist(song7);


   musicPlayer->play_Playlist();

    return 0;
}
