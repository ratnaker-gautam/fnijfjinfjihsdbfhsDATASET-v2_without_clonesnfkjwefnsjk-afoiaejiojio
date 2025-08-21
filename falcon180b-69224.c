//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_NAME_LEN 50
#define MAX_ARTIST_LEN 50
#define MAX_ALBUM_LEN 100
#define MAX_GENRE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
    char genre[MAX_GENRE_LEN];
    int duration;
} Song;

int main() {
    Song library[MAX_SONGS];
    int numSongs = 0;

    // Initialize library
    Song initSong = {"", "", "", "", 0};
    for (int i = 0; i < MAX_SONGS; i++) {
        library[i] = initSong;
    }

    // Add songs
    char input[100];
    while (numSongs < MAX_SONGS) {
        printf("Enter song name: ");
        scanf("%s", input);
        if (strlen(input) > 0) {
            strcpy(library[numSongs].name, input);
            printf("Enter song artist: ");
            scanf("%s", input);
            strcpy(library[numSongs].artist, input);
            printf("Enter song album: ");
            scanf("%s", input);
            strcpy(library[numSongs].album, input);
            printf("Enter song genre: ");
            scanf("%s", input);
            strcpy(library[numSongs].genre, input);
            printf("Enter song duration (in seconds): ");
            scanf("%d", &library[numSongs].duration);
            numSongs++;
        }
    }

    // Display library
    printf("\nMusic Library:\n");
    for (int i = 0; i < numSongs; i++) {
        printf("%d. %s by %s (%s) - %s - %d seconds\n", i + 1, library[i].name, library[i].artist, library[i].album, library[i].genre, library[i].duration);
    }

    return 0;
}