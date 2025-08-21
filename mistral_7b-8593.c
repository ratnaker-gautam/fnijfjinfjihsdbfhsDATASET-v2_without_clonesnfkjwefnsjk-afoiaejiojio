//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARTISTS 100
#define MAX_TITLES 50
#define MAX_TRACKS 20

typedef struct {
    char name[50];
    int age;
    char genre[20];
} Artist;

typedef struct {
    char title[50];
    int length;
    Artist* artist;
} Song;

typedef struct {
    Song tracks[MAX_TRACKS];
    int num_tracks;
} Album;

void initArtist(Artist* artist, char* name, int age, char* genre) {
    strcpy(artist->name, name);
    artist->age = age;
    strcpy(artist->genre, genre);
}

void addSong(Album* album, char* title, int length, Artist* artist) {
    Song newSong;
    strcpy(newSong.title, title);
    newSong.length = length;
    newSong.artist = artist;

    if (album->num_tracks < MAX_TRACKS) {
        album->tracks[album->num_tracks] = newSong;
        album->num_tracks++;
    } else {
        printf("Album has reached maximum capacity.\n");
    }
}

void printSongInfo(Song song) {
    printf("%s - %s (%d minutes)\n", song.title, song.artist->name, song.length / 60);
}

void printAlbumInfo(Album album) {
    printf("----------------------\n");
    printf("Album Title: %s\n", album.tracks[0].title);
    printf("Artist: %s\n", album.tracks[0].artist->name);
    printf("Number of Tracks: %d\n", album.num_tracks);
    printf("----------------------\n");

    for (int i = 0; i < album.num_tracks; i++) {
        printSongInfo(album.tracks[i]);
    }
}

int main() {
    Artist artists[MAX_ARTISTS];
    Album myAlbum;

    initArtist(&artists[0], "John Doe", 30, "Rock");
    initArtist(&artists[1], "Jane Doe", 25, "Pop");

    myAlbum.num_tracks = 0;

    addSong(&myAlbum, "Track 1", 252, &artists[0]);
    addSong(&myAlbum, "Track 2", 180, &artists[0]);
    addSong(&myAlbum, "Track 3", 210, &artists[1]);

    printAlbumInfo(myAlbum);

    return 0;
}