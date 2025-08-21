//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TRACKS 50
#define MAX_CHAR 50

typedef struct Track {
    char title[MAX_CHAR];
    char artist[MAX_CHAR];
    char genre[MAX_CHAR];
    int year;
} Track;

void initializeLibrary(Track library[MAX_TRACKS]) {
    for (int i = 0; i < MAX_TRACKS; i++) {
        library[i].title[0] = '\0';
        library[i].artist[0] = '\0';
        library[i].genre[0] = '\0';
        library[i].year = 0;
    }
}

bool addTrack(Track *library, int index, const char *title, const char *artist, const char *genre, int year) {
    if (index < 0 || index >= MAX_TRACKS) {
        return false;
    }

    strncpy(library[index].title, title, MAX_CHAR);
    strncpy(library[index].artist, artist, MAX_CHAR);
    strncpy(library[index].genre, genre, MAX_CHAR);
    library[index].year = year;

    return true;
}

void printLibrary(const Track *library, int count) {
    printf("The Survivor's Library:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - %s (%d)\n", i + 1, library[i].title, library[i].artist, library[i].year);
    }
}

int main() {
    Track theLastLibrary[MAX_TRACKS];
    int numTracks = 0;

    initializeLibrary(theLastLibrary);

    while (true) {
        printf("\nWelcome to the Last Library, survivor. What would you like to do?\n");
        printf("1. Add a track to the library\n");
        printf("2. Print the library\n");
        printf("3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char title[MAX_CHAR];
                char artist[MAX_CHAR];
                char genre[MAX_CHAR];
                int year;

                printf("Enter the title of the track: ");
                scanf("%s", title);
                printf("Enter the artist: ");
                scanf("%s", artist);
                printf("Enter the genre: ");
                scanf("%s", genre);
                printf("Enter the year: ");
                scanf("%d", &year);

                if (addTrack(theLastLibrary, numTracks, title, artist, genre, year)) {
                    numTracks++;
                    printf("Track added successfully.\n");
                } else {
                    printf("Failed to add track.\n");
                }
                break;
            }
            case 2:
                printLibrary(theLastLibrary, numTracks);
                break;
            case 3:
                printf("Leaving the Last Library...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}