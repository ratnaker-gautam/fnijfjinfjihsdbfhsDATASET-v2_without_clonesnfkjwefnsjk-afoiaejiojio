//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for a song
typedef struct {
    char title[100];
    char artist[100];
    int duration;
} Song;

// Define structure for a playlist
typedef struct {
    char name[100];
    int num_songs;
    Song songs[100];
} Playlist;

// Function to add a song to a playlist
void add_song(Playlist* playlist, Song song) {
    playlist->num_songs++;
    playlist->songs[playlist->num_songs - 1] = song;
}

// Function to remove a song from a playlist
void remove_song(Playlist* playlist, int index) {
    for (int i = index; i < playlist->num_songs - 1; i++) {
        playlist->songs[i] = playlist->songs[i + 1];
    }
    playlist->num_songs--;
}

// Function to print a playlist
void print_playlist(Playlist playlist) {
    printf("Playlist: %s\n", playlist.name);
    printf("Number of songs: %d\n", playlist.num_songs);
    for (int i = 0; i < playlist.num_songs; i++) {
        printf("%s - %s (%d seconds)\n", playlist.songs[i].title, playlist.songs[i].artist, playlist.songs[i].duration);
    }
}

// Function to create a new playlist
Playlist create_playlist(char* name) {
    Playlist playlist;
    strcpy(playlist.name, name);
    playlist.num_songs = 0;
    return playlist;
}

// Function to create a new song
Song create_song(char* title, char* artist, int duration) {
    Song song;
    strcpy(song.title, title);
    strcpy(song.artist, artist);
    song.duration = duration;
    return song;
}

int main() {
    Playlist playlist = create_playlist("My awesome playlist");
    Song song1 = create_song("Bohemian Rhapsody", "Queen", 240);
    Song song2 = create_song("Stairway to Heaven", "Led Zeppelin", 540);
    add_song(&playlist, song1);
    add_song(&playlist, song2);
    print_playlist(playlist);
    remove_song(&playlist, 0);
    print_playlist(playlist);
    return 0;
}