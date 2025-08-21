//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 1000

// Song structure
typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    int duration;
} Song;

// Playlist structure
typedef struct {
    int numSongs;
    Song songs[MAX_SONGS];
} Playlist;

// Function to add a song to a playlist
void addSongToPlaylist(Playlist *playlist, Song song) {
    if (playlist->numSongs >= MAX_SONGS) {
        printf("Playlist is full!\n");
        return;
    }
    playlist->songs[playlist->numSongs++] = song;
}

// Function to play a playlist
void playPlaylist(Playlist playlist) {
    printf("Playing playlist...\n");
    for (int i = 0; i < playlist.numSongs; i++) {
        printf("Song %d: %s - %s (%d seconds)\n", i+1, playlist.songs[i].title, playlist.songs[i].artist, playlist.songs[i].duration);
    }
}

// Function to shuffle a playlist
void shufflePlaylist(Playlist *playlist) {
    for (int i = 0; i < playlist->numSongs; i++) {
        int randIndex = rand() % playlist->numSongs;
        Song temp = playlist->songs[i];
        playlist->songs[i] = playlist->songs[randIndex];
        playlist->songs[randIndex] = temp;
    }
}

int main() {
    // Create a playlist
    Playlist myPlaylist;
    myPlaylist.numSongs = 0;

    // Add some songs to the playlist
    Song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 183};
    Song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 400};
    Song song3 = {"Hotel California", "Eagles", "Hotel California", 237};

    addSongToPlaylist(&myPlaylist, song1);
    addSongToPlaylist(&myPlaylist, song2);
    addSongToPlaylist(&myPlaylist, song3);

    // Shuffle the playlist
    shufflePlaylist(&myPlaylist);

    // Play the playlist
    playPlaylist(myPlaylist);

    return 0;
}