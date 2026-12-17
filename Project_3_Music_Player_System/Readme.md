# MUSIC PLAYER SYSTEM

## Requirement

### Functional requirements
- User can play and  pause sing.
- User can create playlist , add song to playlist .
- User should be able to play the entire playlist in different manner like (sequentially , random , custom etc).
- App should support multiple devices( Bluetooth , wire speaker, headphone etc.)

### Non Functional requirements
- Entire System must be highly scalable.
- Easy to extend and integrate new features (like new device support )

## Core entities 
- Song 
- User
- Player Manager

## Design Pattern 
- For play and pause feature : State design pattern 
- Different playlist startegy : strategy design pattern 
- App should support mulitple device : Adapter Design pattern 

## Happy Flow
- User came and Play a new Song.
- User make a playlist.
- User add few songs into the playlist.
- User can decide what playlist strategy to use for playing the playlist.
- User can use various Output device.
- User can pause and play the Music_player. 

## UML
![Uml Diagram](uml.png)
