//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_TITLE_LEN 100
#define MAX_ARTIST_LEN 50
#define MAX_ALBUM_LEN 100

typedef struct {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
    int duration;
} song;

int main() {
    song library[MAX_SONGS];
    int num_songs = 0;

    // Initialize library
    for (int i = 0; i < MAX_SONGS; i++) {
        strcpy(library[i].title, "");
        strcpy(library[i].artist, "");
        strcpy(library[i].album, "");
        library[i].duration = 0;
    }

    // Add songs to library
    char input[100];
    while (fgets(input, 100, stdin)!= NULL) {
        if (num_songs == MAX_SONGS) {
            printf("Library is full.\n");
            break;
        }
        char *token = strtok(input, ",");
        strcpy(library[num_songs].title, token);
        token = strtok(NULL, ",");
        strcpy(library[num_songs].artist, token);
        token = strtok(NULL, ",");
        strcpy(library[num_songs].album, token);
        library[num_songs].duration = atoi(token);
        num_songs++;
    }

    // Display library
    printf("Library:\n");
    for (int i = 0; i < num_songs; i++) {
        printf("%d. %s by %s (%s) - %d seconds\n", i+1, library[i].title, library[i].artist, library[i].album, library[i].duration);
    }

    return 0;
}