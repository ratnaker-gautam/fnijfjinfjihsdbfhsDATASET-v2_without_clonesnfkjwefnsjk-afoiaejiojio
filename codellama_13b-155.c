//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 50
#define MAX_ALBUM_LENGTH 50
#define MAX_SONG_COUNT 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char album[MAX_ALBUM_LENGTH];
} Song;

typedef struct {
    Song songs[MAX_SONG_COUNT];
    int num_songs;
} MusicLibrary;

void add_song(MusicLibrary* library, char* title, char* artist, char* album) {
    if (library->num_songs < MAX_SONG_COUNT) {
        Song* new_song = &library->songs[library->num_songs];
        strcpy(new_song->title, title);
        strcpy(new_song->artist, artist);
        strcpy(new_song->album, album);
        library->num_songs++;
    }
}

void remove_song(MusicLibrary* library, char* title) {
    for (int i = 0; i < library->num_songs; i++) {
        if (strcmp(library->songs[i].title, title) == 0) {
            for (int j = i; j < library->num_songs - 1; j++) {
                library->songs[j] = library->songs[j + 1];
            }
            library->num_songs--;
            break;
        }
    }
}

void print_song(Song* song) {
    printf("Title: %s\n", song->title);
    printf("Artist: %s\n", song->artist);
    printf("Album: %s\n", song->album);
}

void print_library(MusicLibrary* library) {
    for (int i = 0; i < library->num_songs; i++) {
        print_song(&library->songs[i]);
    }
}

int main() {
    MusicLibrary library = {0};
    add_song(&library, "Song Title 1", "Artist 1", "Album 1");
    add_song(&library, "Song Title 2", "Artist 2", "Album 2");
    add_song(&library, "Song Title 3", "Artist 3", "Album 3");
    remove_song(&library, "Song Title 2");
    print_library(&library);
    return 0;
}