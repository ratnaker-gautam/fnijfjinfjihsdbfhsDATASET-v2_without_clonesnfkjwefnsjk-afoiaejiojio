//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define TITLE_LENGTH 100
#define ARTIST_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
    int year;
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int count;
} MusicLibrary;

// Function Prototypes
void initializeLibrary(MusicLibrary *library);
void addSong(MusicLibrary *library);
void viewSongs(MusicLibrary *library);
int searchSong(MusicLibrary *library, const char *query);
void displayMenu();

int main() {
    MusicLibrary library;
    initializeLibrary(&library);
    int choice;

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character after scanf

        switch (choice) {
            case 1:
                addSong(&library);
                break;
            case 2:
                viewSongs(&library);
                break;
            case 3: {
                char query[TITLE_LENGTH];
                printf("Enter song title or artist to search: ");
                fgets(query, sizeof(query), stdin);
                query[strcspn(query, "\n")] = 0; // Remove newline character
                int index = searchSong(&library, query);
                if (index != -1) {
                    printf("Found Song: %s by %s (%d)\n", library.songs[index].title, library.songs[index].artist, library.songs[index].year);
                } else {
                    printf("Song not found.\n");
                }
                break;
            }
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

void initializeLibrary(MusicLibrary *library) {
    library->count = 0;
}

void addSong(MusicLibrary *library) {
    if (library->count >= MAX_SONGS) {
        printf("Library is full. Cannot add more songs.\n");
        return;
    }

    printf("Enter song title: ");
    fgets(library->songs[library->count].title, TITLE_LENGTH, stdin);
    library->songs[library->count].title[strcspn(library->songs[library->count].title, "\n")] = 0; // Remove newline character

    printf("Enter artist: ");
    fgets(library->songs[library->count].artist, ARTIST_LENGTH, stdin);
    library->songs[library->count].artist[strcspn(library->songs[library->count].artist, "\n")] = 0; // Remove newline character

    printf("Enter year of release: ");
    scanf("%d", &library->songs[library->count].year);
    getchar(); // To consume newline character

    library->count++;
    printf("Song added successfully!\n");
}

void viewSongs(MusicLibrary *library) {
    if (library->count == 0) {
        printf("No songs in the library.\n");
        return;
    }

    printf("Songs in the library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s (%d)\n", i + 1, library->songs[i].title, library->songs[i].artist, library->songs[i].year);
    }
}

int searchSong(MusicLibrary *library, const char *query) {
    for (int i = 0; i < library->count; i++) {
        if (strcasecmp(library->songs[i].title, query) == 0 || strcasecmp(library->songs[i].artist, query) == 0) {
            return i;
        }
    }
    return -1; // Song not found
}

void displayMenu() {
    printf("\n--- Music Library Management System ---\n");
    printf("1. Add Song\n");
    printf("2. View Songs\n");
    printf("3. Search Song\n");
    printf("4. Exit\n");
}