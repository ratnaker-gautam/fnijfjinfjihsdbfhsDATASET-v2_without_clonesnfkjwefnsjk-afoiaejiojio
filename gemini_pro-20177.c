//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct song {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int track_number;
    int duration; // in seconds
};

struct playlist {
    char name[50];
    struct song songs[100];
    int num_songs;
};

struct library {
    struct playlist playlists[100];
    int num_playlists;
};

// Function to create a new library
struct library *create_library() {
    struct library *library = malloc(sizeof(struct library));
    library->num_playlists = 0;
    return library;
}

// Function to add a new playlist to a library
void add_playlist(struct library *library, char *name) {
    strcpy(library->playlists[library->num_playlists].name, name);
    library->playlists[library->num_playlists].num_songs = 0;
    library->num_playlists++;
}

// Function to add a new song to a playlist
void add_song(struct playlist *playlist, struct song *song) {
    playlist->songs[playlist->num_songs++] = *song;
}

// Function to print a playlist
void print_playlist(struct playlist *playlist) {
    printf("Playlist: %s\n", playlist->name);
    for (int i = 0; i < playlist->num_songs; i++) {
        printf("\t%d. %s by %s (%d)\n", i + 1, playlist->songs[i].title, playlist->songs[i].artist, playlist->songs[i].year);
    }
}

// Function to search for a song in a library
struct song *search_song(struct library *library, char *title) {
    for (int i = 0; i < library->num_playlists; i++) {
        for (int j = 0; j < library->playlists[i].num_songs; j++) {
            if (strcmp(library->playlists[i].songs[j].title, title) == 0) {
                return &library->playlists[i].songs[j];
            }
        }
    }
    return NULL;
}

// Function to delete a song from a playlist
void delete_song(struct playlist *playlist, int index) {
    for (int i = index; i < playlist->num_songs - 1; i++) {
        playlist->songs[i] = playlist->songs[i + 1];
    }
    playlist->num_songs--;
}

// Function to delete a playlist from a library
void delete_playlist(struct library *library, int index) {
    for (int i = index; i < library->num_playlists - 1; i++) {
        library->playlists[i] = library->playlists[i + 1];
    }
    library->num_playlists--;
}

// Function to free the memory allocated for a library
void free_library(struct library *library) {
    for (int i = 0; i < library->num_playlists; i++) {
        free(library->playlists[i].songs);
    }
    free(library);
}

// Main function
int main() {
    // Create a new library
    struct library *library = create_library();

    // Add some playlists to the library
    add_playlist(library, "My Favorite Songs");
    add_playlist(library, "Workout Music");
    add_playlist(library, "Chill Out");

    // Add some songs to the playlists
    struct song song1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1, 352};
    add_song(&library->playlists[0], &song1);

    struct song song2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 1, 480};
    add_song(&library->playlists[0], &song2);

    struct song song3 = {"Imagine", "John Lennon", "Imagine", 1971, 1, 180};
    add_song(&library->playlists[0], &song3);

    struct song song4 = {"Eye of the Tiger", "Survivor", "Eye of the Tiger", 1982, 1, 210};
    add_song(&library->playlists[1], &song4);

    struct song song5 = {"Livin' on a Prayer", "Bon Jovi", "Slippery When Wet", 1986, 1, 240};
    add_song(&library->playlists[1], &song5);

    // Print the playlists
    for (int i = 0; i < library->num_playlists; i++) {
        print_playlist(&library->playlists[i]);
    }

    // Search for a song
    struct song *song = search_song(library, "Imagine");
    if (song != NULL) {
        printf("Found the song: %s by %s (%d)\n", song->title, song->artist, song->year);
    } else {
        printf("Song not found.\n");
    }

    // Delete a song
    delete_song(&library->playlists[0], 1);

    // Print the playlists again
    for (int i = 0; i < library->num_playlists; i++) {
        print_playlist(&library->playlists[i]);
    }

    // Delete a playlist
    delete_playlist(library, 2);

    // Print the playlists again
    for (int i = 0; i < library->num_playlists; i++) {
        print_playlist(&library->playlists[i]);
    }

    // Free the memory allocated for the library
    free_library(library);

    return 0;
}