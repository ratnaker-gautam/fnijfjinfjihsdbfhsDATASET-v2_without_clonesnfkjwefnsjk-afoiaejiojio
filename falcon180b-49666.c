//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_ALBUMS 50
#define MAX_ARTISTS 50
#define MAX_PLAYLISTS 50
#define MAX_SONG_LENGTH 50
#define MAX_PLAYLIST_LENGTH 100

typedef struct {
    char name[MAX_SONG_LENGTH];
    char artist[MAX_SONG_LENGTH];
    char album[MAX_SONG_LENGTH];
    int length;
} Song;

typedef struct {
    char name[MAX_SONG_LENGTH];
    int numSongs;
    Song songs[MAX_SONG_LENGTH];
} Album;

typedef struct {
    char name[MAX_SONG_LENGTH];
    int numAlbums;
    Album albums[MAX_SONG_LENGTH];
} Artist;

typedef struct {
    char name[MAX_SONG_LENGTH];
    int numSongs;
    Song songs[MAX_SONG_LENGTH];
} Playlist;

int main() {
    int choice;
    char input[MAX_SONG_LENGTH];

    Artist artists[MAX_ARTISTS];
    Album albums[MAX_ALBUMS];
    Song songs[MAX_SONGS];
    Playlist playlists[MAX_PLAYLISTS];

    int numArtists = 0;
    int numAlbums = 0;
    int numSongs = 0;
    int numPlaylists = 0;

    while (1) {
        printf("1. Add artist\n2. Add album\n3. Add song\n4. Add playlist\n5. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter artist name: ");
            scanf("%s", input);
            strcpy(artists[numArtists].name, input);
            numArtists++;
        } else if (choice == 2) {
            printf("Enter album name: ");
            scanf("%s", input);
            strcpy(albums[numAlbums].name, input);
            numAlbums++;
        } else if (choice == 3) {
            printf("Enter song name: ");
            scanf("%s", input);
            strcpy(songs[numSongs].name, input);
            printf("Enter artist name: ");
            scanf("%s", input);
            strcpy(songs[numSongs].artist, input);
            printf("Enter album name: ");
            scanf("%s", input);
            strcpy(songs[numSongs].album, input);
            printf("Enter song length: ");
            scanf("%d", &songs[numSongs].length);
            numSongs++;
        } else if (choice == 4) {
            printf("Enter playlist name: ");
            scanf("%s", input);
            strcpy(playlists[numPlaylists].name, input);
            numPlaylists++;
        } else if (choice == 5) {
            exit(0);
        }
    }

    return 0;
}