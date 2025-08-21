//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a song
typedef struct {
    char title[100];
    char artist[50];
    int duration;
    char genre[20];
} Song;

// Define the structure of a playlist
typedef struct {
    char name[50];
    int num_songs;
    Song songs[100];
} Playlist;

// Function to add a song to a playlist
void add_song(Playlist* playlist, Song song) {
    playlist->songs[playlist->num_songs++] = song;
}

// Function to remove a song from a playlist
void remove_song(Playlist* playlist, int index) {
    for (int i = index; i < playlist->num_songs - 1; i++) {
        playlist->songs[i] = playlist->songs[i + 1];
    }
    playlist->num_songs--;
}

// Function to play a playlist
void play_playlist(Playlist playlist) {
    printf("Playing playlist %s:\n", playlist.name);
    for (int i = 0; i < playlist.num_songs; i++) {
        printf("%s by %s (duration: %d seconds, genre: %s)\n", playlist.songs[i].title, playlist.songs[i].artist, playlist.songs[i].duration, playlist.songs[i].genre);
    }
}

// Main function
int main() {
    // Create a playlist
    Playlist my_playlist = {"Romantic Songs", 0};

    // Add songs to the playlist
    Song song1 = {"Unchained Melody", "The Righteous Brothers", 210, "Romantic"};
    Song song2 = {"Can't Help Falling in Love", "Elvis Presley", 196, "Romantic"};
    Song song3 = {"I Will Always Love You", "Whitney Houston", 225, "Romantic"};
    add_song(&my_playlist, song1);
    add_song(&my_playlist, song2);
    add_song(&my_playlist, song3);

    // Play the playlist
    play_playlist(my_playlist);

    return 0;
}