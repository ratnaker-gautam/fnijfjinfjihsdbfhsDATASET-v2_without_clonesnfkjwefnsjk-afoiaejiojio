//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: systematic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

// structure for a song
struct Song {
    char title[50];
    char artist[50];
    int duration;
    int year;
    char genre[20];
};

// structure for a playlist
struct Playlist {
    char name[50];
    int num_songs;
    struct Song songs[MAX];
};

// function to add a song to the playlist
void addSong(struct Playlist* playlist, struct Song song) {
    playlist->num_songs++;
    playlist->songs[playlist->num_songs-1] = song;
}

// function to print a song
void printSong(struct Song song) {
    printf("Title: %s\n", song.title);
    printf("Artist: %s\n", song.artist);
    printf("Duration: %d seconds\n", song.duration);
    printf("Year: %d\n", song.year);
    printf("Genre: %s\n", song.genre);
}

// function to print a playlist
void printPlaylist(struct Playlist playlist) {
    printf("Playlist Name: %s\n", playlist.name);
    printf("Number of Songs: %d\n", playlist.num_songs);
    for(int i=0; i<playlist.num_songs; i++) {
        printSong(playlist.songs[i]);
    }
}

// main function
int main() {
    struct Song songs[MAX];
    struct Playlist playlists[MAX];
    int num_playlists = 0;

    // add songs to the library
    strcpy(songs[0].title, "Bohemian Rhapsody");
    strcpy(songs[0].artist, "Queen");
    songs[0].duration = 183;
    songs[0].year = 1975;
    strcpy(songs[0].genre, "Rock");

    strcpy(songs[1].title, "Stairway to Heaven");
    strcpy(songs[1].artist, "Led Zeppelin");
    songs[1].duration = 420;
    songs[1].year = 1971;
    strcpy(songs[1].genre, "Rock");

    strcpy(songs[2].title, "Smells Like Teen Spirit");
    strcpy(songs[2].artist, "Nirvana");
    songs[2].duration = 171;
    songs[2].year = 1991;
    strcpy(songs[2].genre, "Grunge");

    // create playlists
    strcpy(playlists[0].name, "Classic Rock");
    addSong(playlists+0, songs[0]);
    addSong(playlists+0, songs[1]);

    strcpy(playlists[1].name, "90s Grunge");
    addSong(playlists+1, songs[2]);

    // print playlists
    for(int i=0; i<num_playlists; i++) {
        printPlaylist(playlists[i]);
    }

    return 0;
}