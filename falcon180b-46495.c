//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ALBUMS 50

typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    int duration;
    int track_num;
} Song;

typedef struct {
    char title[100];
    int num_songs;
    Song songs[MAX_SONGS];
} Album;

Album albums[MAX_ALBUMS];
int num_albums = 0;

void add_song(Song* song) {
    if (num_albums == MAX_ALBUMS) {
        printf("Error: Maximum number of albums reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_albums; i++) {
        if (strcmp(albums[i].title, song->album) == 0) {
            albums[i].num_songs++;
            albums[i].songs[albums[i].num_songs - 1] = *song;
            return;
        }
    }

    strcpy(albums[num_albums].title, song->album);
    albums[num_albums].num_songs = 1;
    albums[num_albums].songs[0] = *song;
    num_albums++;
}

void print_albums() {
    printf("Albums:\n");
    int i;
    for (i = 0; i < num_albums; i++) {
        printf(" %s:\n", albums[i].title);
        int j;
        for (j = 0; j < albums[i].num_songs; j++) {
            printf("  %s - %s (Track %d, Duration: %d seconds)\n", albums[i].songs[j].title, albums[i].songs[j].artist, albums[i].songs[j].track_num, albums[i].songs[j].duration);
        }
    }
}

int main() {
    Song song1 = {"Hello", "Adele", "25", 240, 1};
    Song song2 = {"When We Were Young", "Adele", "25", 210, 2};
    Song song3 = {"Send My Love (To Your New Lover)", "Adele", "25", 201, 3};

    add_song(&song1);
    add_song(&song2);
    add_song(&song3);

    print_albums();

    return 0;
}