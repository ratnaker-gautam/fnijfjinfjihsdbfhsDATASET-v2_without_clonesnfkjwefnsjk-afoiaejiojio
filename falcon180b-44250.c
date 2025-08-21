//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 10000

typedef struct {
    char title[50];
    char artist[50];
    char album[100];
    char genre[20];
    char year[5];
    int duration;
    int track_number;
    int bitrate;
} Song;

typedef struct {
    Song songs[MAX_SIZE];
    int size;
} Playlist;

void init_playlist(Playlist* playlist) {
    memset(playlist, 0, sizeof(Playlist));
}

void add_song(Playlist* playlist, Song song) {
    if (playlist->size >= MAX_SIZE) {
        printf("Error: Playlist is full.\n");
        return;
    }
    playlist->songs[playlist->size] = song;
    playlist->size++;
}

void print_playlist(Playlist playlist) {
    printf("Playlist:\n");
    for (int i = 0; i < playlist.size; i++) {
        printf("%d. %s - %s (%s) [%d]\n", i+1, playlist.songs[i].title, playlist.songs[i].artist, playlist.songs[i].album, playlist.songs[i].duration);
    }
}

int main() {
    Song song;
    Playlist playlist;
    init_playlist(&playlist);
    int choice;
    do {
        printf("1. Add song\n2. Print playlist\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter song title: ");
                scanf("%s", song.title);
                printf("Enter artist name: ");
                scanf("%s", song.artist);
                printf("Enter album name: ");
                scanf("%s", song.album);
                printf("Enter genre: ");
                scanf("%s", song.genre);
                printf("Enter year: ");
                scanf("%s", song.year);
                printf("Enter duration in seconds: ");
                scanf("%d", &song.duration);
                printf("Enter track number: ");
                scanf("%d", &song.track_number);
                printf("Enter bitrate in kbps: ");
                scanf("%d", &song.bitrate);
                add_song(&playlist, song);
                break;
            case 2:
                print_playlist(playlist);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);
    return 0;
}