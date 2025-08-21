//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    int year;
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int count;
} MusicLibrary;

void addSong(MusicLibrary *library);
void displaySongs(const MusicLibrary *library);
void searchSong(const MusicLibrary *library);
void deleteSong(MusicLibrary *library);
void mainMenu(MusicLibrary *library);

int main() {
    MusicLibrary library = { .count = 0 };
    mainMenu(&library);
    return 0;
}

void mainMenu(MusicLibrary *library) {
    int choice;
    do {
        printf("\n--- Music Library Management System ---\n");
        printf("1. Add Song\n");
        printf("2. Display Songs\n");
        printf("3. Search for Song\n");
        printf("4. Delete Song\n");
        printf("5. Exit\n");
        printf("Select an option (1-5): ");
        scanf("%d", &choice);
        getchar();  // Clear newline character from input buffer

        switch (choice) {
            case 1:
                addSong(library);
                break;
            case 2:
                displaySongs(library);
                break;
            case 3:
                searchSong(library);
                break;
            case 4:
                deleteSong(library);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 5);
}

void addSong(MusicLibrary *library) {
    if (library->count >= MAX_SONGS) {
        printf("Library is full! Cannot add more songs.\n");
        return;
    }
    Song newSong;
    printf("Enter song title: ");
    fgets(newSong.title, MAX_TITLE_LENGTH, stdin);
    strtok(newSong.title, "\n");  // Remove newline character
    printf("Enter artist: ");
    fgets(newSong.artist, MAX_ARTIST_LENGTH, stdin);
    strtok(newSong.artist, "\n");  // Remove newline character
    printf("Enter release year: ");
    scanf("%d", &newSong.year);
    getchar();  // Clear newline character from input buffer

    library->songs[library->count++] = newSong;
    printf("Song added successfully!\n");
}

void displaySongs(const MusicLibrary *library) {
    if (library->count == 0) {
        printf("No songs in the library!\n");
        return;
    }
    printf("\n--- Song List ---\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s (%d)\n", i + 1, library->songs[i].title, library->songs[i].artist, library->songs[i].year);
    }
}

void searchSong(const MusicLibrary *library) {
    char searchTitle[MAX_TITLE_LENGTH];
    printf("Enter song title to search: ");
    fgets(searchTitle, MAX_TITLE_LENGTH, stdin);
    strtok(searchTitle, "\n");  // Remove newline character

    int found = 0;
    for (int i = 0; i < library->count; i++) {
        if (strcasecmp(library->songs[i].title, searchTitle) == 0) {
            printf("Found: %s by %s (%d)\n", library->songs[i].title, library->songs[i].artist, library->songs[i].year);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Song not found in the library.\n");
    }
}

void deleteSong(MusicLibrary *library) {
    int index;
    displaySongs(library);
    printf("Enter the number of the song to delete: ");
    scanf("%d", &index);
    getchar();  // Clear newline character from input buffer

    if (index < 1 || index > library->count) {
        printf("Invalid selection!\n");
        return;
    }

    for (int i = index - 1; i < library->count - 1; i++) {
        library->songs[i] = library->songs[i + 1];  // Shift songs left
    }
    library->count--;
    printf("Song deleted successfully!\n");
}