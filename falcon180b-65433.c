//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_SONG_NAME_LENGTH 50
#define MAX_ARTIST_NAME_LENGTH 50

// Define the structure for a song
typedef struct {
    char songName[MAX_SONG_NAME_LENGTH];
    char artistName[MAX_ARTIST_NAME_LENGTH];
    int duration;
} Song;

// Define the structure for a playlist
typedef struct {
    Song songs[MAX_SONGS];
    int numSongs;
} Playlist;

// Function to initialize an empty playlist
void initPlaylist(Playlist* playlist) {
    playlist->numSongs = 0;
}

// Function to add a song to a playlist
void addSong(Playlist* playlist, Song song) {
    if (playlist->numSongs >= MAX_SONGS) {
        printf("Error: Playlist is full.\n");
        return;
    }
    playlist->songs[playlist->numSongs++] = song;
}

// Function to print a playlist
void printPlaylist(Playlist playlist) {
    printf("Playlist:\n");
    for (int i = 0; i < playlist.numSongs; i++) {
        printf("%s by %s (%d seconds)\n", playlist.songs[i].songName, playlist.songs[i].artistName, playlist.songs[i].duration);
    }
}

// Function to create a new song
Song createSong(char* songName, char* artistName, int duration) {
    Song song;
    strncpy(song.songName, songName, MAX_SONG_NAME_LENGTH);
    strncpy(song.artistName, artistName, MAX_ARTIST_NAME_LENGTH);
    song.duration = duration;
    return song;
}

// Main function
int main() {
    // Create a new playlist
    Playlist playlist;
    initPlaylist(&playlist);

    // Create some songs
    Song song1 = createSong("Bohemian Rhapsody", "Queen", 183);
    Song song2 = createSong("Stairway to Heaven", "Led Zeppelin", 286);
    Song song3 = createSong("Hotel California", "Eagles", 236);

    // Add the songs to the playlist
    addSong(&playlist, song1);
    addSong(&playlist, song2);
    addSong(&playlist, song3);

    // Print the playlist
    printPlaylist(playlist);

    return 0;
}