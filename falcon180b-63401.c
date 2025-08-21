//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 1000
#define MAX_PLAYLISTS 100

typedef struct song {
    char title[100];
    char artist[100];
    char album[100];
    char genre[50];
    int duration;
    int year;
} Song;

typedef struct playlist {
    char name[50];
    int num_songs;
    Song songs[MAX_SONGS];
} Playlist;

void add_song(Playlist *playlist, int index) {
    printf("Enter song title: ");
    scanf("%s", &playlist->songs[index].title);
    printf("Enter song artist: ");
    scanf("%s", &playlist->songs[index].artist);
    printf("Enter song album: ");
    scanf("%s", &playlist->songs[index].album);
    printf("Enter song genre: ");
    scanf("%s", &playlist->songs[index].genre);
    printf("Enter song duration (in seconds): ");
    scanf("%d", &playlist->songs[index].duration);
    printf("Enter song release year: ");
    scanf("%d", &playlist->songs[index].year);
}

void add_playlist(Playlist playlists[], int num_playlists) {
    printf("Enter playlist name: ");
    scanf("%s", &playlists[num_playlists].name);
    printf("Enter number of songs in playlist: ");
    scanf("%d", &playlists[num_playlists].num_songs);
    for (int i = 0; i < playlists[num_playlists].num_songs; i++) {
        add_song(&playlists[num_playlists], i);
    }
}

void display_playlist(Playlist playlist) {
    printf("Playlist name: %s\n", playlist.name);
    printf("Number of songs: %d\n", playlist.num_songs);
    for (int i = 0; i < playlist.num_songs; i++) {
        printf("Song %d:\n", i+1);
        printf("Title: %s\n", playlist.songs[i].title);
        printf("Artist: %s\n", playlist.songs[i].artist);
        printf("Album: %s\n", playlist.songs[i].album);
        printf("Genre: %s\n", playlist.songs[i].genre);
        printf("Duration: %d seconds\n", playlist.songs[i].duration);
        printf("Release year: %d\n\n", playlist.songs[i].year);
    }
}

void main() {
    int num_playlists;
    printf("Enter number of playlists: ");
    scanf("%d", &num_playlists);
    Playlist playlists[MAX_PLAYLISTS];
    for (int i = 0; i < num_playlists; i++) {
        add_playlist(playlists, i);
    }
    int choice;
    do {
        printf("\n1. Display all playlists\n2. Add new playlist\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                for (int i = 0; i < num_playlists; i++) {
                    display_playlist(playlists[i]);
                }
                break;
            case 2:
                add_playlist(playlists, num_playlists);
                num_playlists++;
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);
}