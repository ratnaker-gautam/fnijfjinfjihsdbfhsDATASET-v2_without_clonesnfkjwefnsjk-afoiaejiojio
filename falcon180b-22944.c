//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char title[MAX_SIZE];
    char artist[MAX_SIZE];
    char album[MAX_SIZE];
    int year;
    int duration;
    int genre;
} Song;

typedef struct {
    Song songs[MAX_SIZE];
    int num_songs;
} MusicLibrary;

void initLibrary(MusicLibrary* library) {
    library->num_songs = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        memset(&library->songs[i], 0, sizeof(Song));
    }
}

void addSong(MusicLibrary* library, Song* song) {
    if (library->num_songs >= MAX_SIZE) {
        printf("Library is full!\n");
        return;
    }
    memcpy(&library->songs[library->num_songs], song, sizeof(Song));
    library->num_songs++;
}

void printLibrary(MusicLibrary* library) {
    printf("Music Library:\n");
    printf("----------------\n");
    printf("Number of Songs: %d\n", library->num_songs);
    printf("----------------\n");
    for (int i = 0; i < library->num_songs; i++) {
        printf("Song %d:\n", i+1);
        printf("Title: %s\n", library->songs[i].title);
        printf("Artist: %s\n", library->songs[i].artist);
        printf("Album: %s\n", library->songs[i].album);
        printf("Year: %d\n", library->songs[i].year);
        printf("Duration: %d seconds\n", library->songs[i].duration);
        printf("Genre: %d\n", library->songs[i].genre);
        printf("----------------\n");
    }
}

int main() {
    MusicLibrary library;
    initLibrary(&library);
    Song song1 = {"Song 1", "Artist 1", "Album 1", 2021, 180, 1};
    Song song2 = {"Song 2", "Artist 2", "Album 2", 2020, 120, 2};
    addSong(&library, &song1);
    addSong(&library, &song2);
    printLibrary(&library);
    return 0;
}