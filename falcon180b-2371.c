//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

typedef struct {
    char title[50];
    char artist[50];
    char album[50];
    int year;
} Song;

void addSong(Song* library[], int numSongs) {
    Song newSong;
    printf("Enter song title: ");
    scanf("%s", newSong.title);
    printf("Enter artist name: ");
    scanf("%s", newSong.artist);
    printf("Enter album name: ");
    scanf("%s", newSong.album);
    printf("Enter year: ");
    scanf("%d", &newSong.year);

    int i;
    for (i = 0; i < numSongs; i++) {
        if (library[i] == NULL) {
            library[i] = &newSong;
            break;
        }
    }

    if (i == numSongs) {
        printf("Library is full! ");
    }
}

void displaySongs(Song* library[], int numSongs) {
    int i;
    for (i = 0; i < numSongs; i++) {
        if (library[i]!= NULL) {
            printf("%s - %s - %s (%d)\n", library[i]->title, library[i]->artist, library[i]->album, library[i]->year);
        }
    }
}

void searchSong(Song* library[], int numSongs, char* query) {
    int i;
    for (i = 0; i < numSongs; i++) {
        if (library[i]!= NULL) {
            if (strcmp(query, library[i]->title) == 0 || strcmp(query, library[i]->artist) == 0 || strcmp(query, library[i]->album) == 0) {
                printf("%s - %s - %s (%d)\n", library[i]->title, library[i]->artist, library[i]->album, library[i]->year);
            }
        }
    }
}

int main() {
    Song library[MAX_SONGS];
    int numSongs = 0;

    while (numSongs < MAX_SONGS) {
        int choice;
        printf("\n1. Add song\n2. Display songs\n3. Search song\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addSong(library, numSongs);
                break;
            case 2:
                displaySongs(library, numSongs);
                break;
            case 3:
                char query[50];
                printf("Enter search query: ");
                scanf("%s", query);
                searchSong(library, numSongs, query);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! ");
        }
    }

    return 0;
}