//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Song {
    char title[100];
    char artist[100];
    char genre[50];
    int rating;
} Song;

typedef struct Library {
    int num_songs;
    Song songs[100];
} Library;

void addSong(Library* library, const char* title, const char* artist, const char* genre, int rating) {
    library->num_songs++;
    strcpy(library->songs[library->num_songs - 1].title, title);
    strcpy(library->songs[library->num_songs - 1].artist, artist);
    strcpy(library->songs[library->num_songs - 1].genre, genre);
    library->songs[library->num_songs - 1].rating = rating;
}

void removeSong(Library* library, int index) {
    for (int i = index; i < library->num_songs - 1; i++) {
        strcpy(library->songs[i].title, library->songs[i + 1].title);
        strcpy(library->songs[i].artist, library->songs[i + 1].artist);
        strcpy(library->songs[i].genre, library->songs[i + 1].genre);
        library->songs[i].rating = library->songs[i + 1].rating;
    }
    library->num_songs--;
}

int main() {
    Library library;
    library.num_songs = 0;

    addSong(&library, "Shocked", "Elvis Presley", "Rock", 5);
    addSong(&library, "Bohemian Rhapsody", "Queen", "Rock", 4);
    addSong(&library, "Stairway to Heaven", "Led Zeppelin", "Rock", 5);

    printf("Library:\n");
    for (int i = 0; i < library.num_songs; i++) {
        printf("Song %d:\n", i + 1);
        printf("Title: %s\n", library.songs[i].title);
        printf("Artist: %s\n", library.songs[i].artist);
        printf("Genre: %s\n", library.songs[i].genre);
        printf("Rating: %d\n\n", library.songs[i].rating);
    }

    removeSong(&library, 1);

    printf("Library:\n");
    for (int i = 0; i < library.num_songs; i++) {
        printf("Song %d:\n", i + 1);
        printf("Title: %s\n", library.songs[i].title);
        printf("Artist: %s\n", library.songs[i].artist);
        printf("Genre: %s\n", library.songs[i].genre);
        printf("Rating: %d\n\n", library.songs[i].rating);
    }

    return 0;
}