//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: statistical
// Music Library Management System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store information of a song
struct song {
    char title[50];
    char artist[50];
    int year;
    char genre[50];
};

// Structure to store information of a playlist
struct playlist {
    char name[50];
    struct song songs[100];
    int num_songs;
};

// Function to add a song to a playlist
void add_song(struct playlist *playlist, struct song song) {
    playlist->songs[playlist->num_songs] = song;
    playlist->num_songs++;
}

// Function to remove a song from a playlist
void remove_song(struct playlist *playlist, int index) {
    if (index < 0 || index >= playlist->num_songs) {
        printf("Invalid index\n");
        return;
    }
    for (int i = index; i < playlist->num_songs - 1; i++) {
        playlist->songs[i] = playlist->songs[i + 1];
    }
    playlist->num_songs--;
}

// Function to search for a song in a playlist
struct song *search_song(struct playlist *playlist, char *title) {
    for (int i = 0; i < playlist->num_songs; i++) {
        if (strcmp(playlist->songs[i].title, title) == 0) {
            return &playlist->songs[i];
        }
    }
    return NULL;
}

// Function to print a playlist
void print_playlist(struct playlist *playlist) {
    printf("Playlist: %s\n", playlist->name);
    for (int i = 0; i < playlist->num_songs; i++) {
        printf("%d. %s - %s (%d)\n", i + 1, playlist->songs[i].title, playlist->songs[i].artist, playlist->songs[i].year);
    }
}

int main() {
    struct playlist playlist = {"My Playlist", {0}, 0};

    // Add some songs to the playlist
    struct song song1 = {"Song 1", "Artist 1", 2020, "Pop"};
    struct song song2 = {"Song 2", "Artist 2", 2021, "Rock"};
    struct song song3 = {"Song 3", "Artist 3", 2022, "Jazz"};
    add_song(&playlist, song1);
    add_song(&playlist, song2);
    add_song(&playlist, song3);

    // Remove a song from the playlist
    remove_song(&playlist, 1);

    // Search for a song in the playlist
    struct song *found_song = search_song(&playlist, "Song 2");
    if (found_song != NULL) {
        printf("Found song: %s - %s (%d)\n", found_song->title, found_song->artist, found_song->year);
    }

    // Print the playlist
    print_playlist(&playlist);

    return 0;
}