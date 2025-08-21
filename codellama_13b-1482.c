//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a song
typedef struct {
    char* name;
    char* artist;
    int length;
} Song;

// Define the structure for a playlist
typedef struct {
    char* name;
    Song* songs;
    int num_songs;
} Playlist;

// Define the structure for a music library
typedef struct {
    Playlist* playlists;
    int num_playlists;
} MusicLibrary;

// Function to create a new playlist
Playlist* create_playlist(char* name) {
    Playlist* playlist = malloc(sizeof(Playlist));
    playlist->name = name;
    playlist->songs = NULL;
    playlist->num_songs = 0;
    return playlist;
}

// Function to add a song to a playlist
void add_song_to_playlist(Playlist* playlist, char* name, char* artist, int length) {
    Song* new_song = malloc(sizeof(Song));
    new_song->name = name;
    new_song->artist = artist;
    new_song->length = length;
    playlist->songs = realloc(playlist->songs, (playlist->num_songs + 1) * sizeof(Song));
    playlist->songs[playlist->num_songs] = *new_song;
    playlist->num_songs++;
}

// Function to create a new music library
MusicLibrary* create_music_library() {
    MusicLibrary* library = malloc(sizeof(MusicLibrary));
    library->playlists = NULL;
    library->num_playlists = 0;
    return library;
}

// Function to add a playlist to a music library
void add_playlist_to_library(MusicLibrary* library, Playlist* playlist) {
    library->playlists = realloc(library->playlists, (library->num_playlists + 1) * sizeof(Playlist));
    library->playlists[library->num_playlists] = *playlist;
    library->num_playlists++;
}

// Function to print a playlist
void print_playlist(Playlist* playlist) {
    printf("Playlist: %s\n", playlist->name);
    for (int i = 0; i < playlist->num_songs; i++) {
        Song* song = &playlist->songs[i];
        printf("  Song %d: %s by %s (%d minutes)\n", i + 1, song->name, song->artist, song->length);
    }
}

// Function to print a music library
void print_music_library(MusicLibrary* library) {
    printf("Music Library:\n");
    for (int i = 0; i < library->num_playlists; i++) {
        Playlist* playlist = &library->playlists[i];
        print_playlist(playlist);
    }
}

int main() {
    // Create a music library
    MusicLibrary* library = create_music_library();

    // Create playlists
    Playlist* playlist1 = create_playlist("Rock");
    Playlist* playlist2 = create_playlist("Pop");

    // Add songs to playlists
    add_song_to_playlist(playlist1, "Bohemian Rhapsody", "Queen", 5);
    add_song_to_playlist(playlist1, "Stairway to Heaven", "Led Zeppelin", 5);
    add_song_to_playlist(playlist2, "I Will Survive", "Gloria Gaynor", 3);
    add_song_to_playlist(playlist2, "Can't Stop the Feeling", "Justin Timberlake", 3);

    // Add playlists to library
    add_playlist_to_library(library, playlist1);
    add_playlist_to_library(library, playlist2);

    // Print the library
    print_music_library(library);

    // Free memory
    free(playlist1);
    free(playlist2);
    free(library);

    return 0;
}