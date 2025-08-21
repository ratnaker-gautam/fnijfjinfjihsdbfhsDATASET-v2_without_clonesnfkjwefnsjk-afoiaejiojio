//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: synchronous
#include <stdio.h>
#include <string.h>

typedef struct {
    char artist[50];
    char album[50];
    char genre[50];
    char year[10];
    char song[50];
} song_t;

typedef struct {
    int id;
    song_t songs[100];
    char name[50];
} library_t;

void add_song(library_t *library, const char *artist, const char *album, const char *genre, const char *year, const char *song) {
    song_t new_song;
    strcpy(new_song.artist, artist);
    strcpy(new_song.album, album);
    strcpy(new_song.genre, genre);
    strcpy(new_song.year, year);
    strcpy(new_song.song, song);
    library->songs[library->id] = new_song;
    library->id++;
}

void display_library(library_t *library) {
    int i;
    printf("Library Name: %s\n", library->name);
    printf("Number of Songs: %d\n", library->id);
    printf("Songs:\n");
    for (i = 0; i < library->id; i++) {
        printf("Artist: %s\n", library->songs[i].artist);
        printf("Album: %s\n", library->songs[i].album);
        printf("Genre: %s\n", library->songs[i].genre);
        printf("Year: %s\n", library->songs[i].year);
        printf("Song: %s\n", library->songs[i].song);
        printf("\n");
    }
}

int main() {
    library_t library;
    library.id = 0;
    strcpy(library.name, "My Music Library");
    add_song(&library, "The Beatles", "Abbey Road", "Rock", "1969", "Come Together");
    add_song(&library, "Led Zeppelin", "Led Zeppelin IV", "Rock", "1971", "Stairway to Heaven");
    display_library(&library);
    return 0;
}