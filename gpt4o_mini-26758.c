//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS        100
#define MAX_TITLE_LEN    100
#define MAX_ARTIST_LEN   100

typedef struct Song {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
} Song;

typedef struct MusicLibrary {
    Song songs[MAX_SONGS];
    int count;
} MusicLibrary;

// Function prototypes
void addSong(MusicLibrary *library);
void viewSongs(const MusicLibrary *library);
void deleteSong(MusicLibrary *library);
void clearScreen();

int main() {
    MusicLibrary library = { .count = 0 };
    int choice;

    do {
        clearScreen();
        printf("=== Music Library Management System ===\n");
        printf("1. Add Song\n");
        printf("2. View Songs\n");
        printf("3. Delete Song\n");
        printf("4. Exit\n");
        printf("=====================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addSong(&library);
                break;
            case 2:
                viewSongs(&library);
                break;
            case 3:
                deleteSong(&library);
                break;
            case 4:
                printf("Exiting... See you next time!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
        printf("Press Enter to continue...");
        while (getchar() != '\n'); // wait for user to press Enter
        getchar(); // get the actual Enter key
    } while (choice != 4);

    return 0;
}

void addSong(MusicLibrary *library) {
    if (library->count >= MAX_SONGS) {
        printf("Library is full! Cannot add more songs.\n");
        return;
    }
    
    printf("Enter Song Title: ");
    getchar(); // consume newline
    fgets(library->songs[library->count].title, MAX_TITLE_LEN, stdin);
    library->songs[library->count].title[strcspn(library->songs[library->count].title, "\n")] = '\0'; // remove newline
    
    printf("Enter Artist Name: ");
    fgets(library->songs[library->count].artist, MAX_ARTIST_LEN, stdin);
    library->songs[library->count].artist[strcspn(library->songs[library->count].artist, "\n")] = '\0'; // remove newline
    
    library->count++;
    printf("Song added successfully!\n");
}

void viewSongs(const MusicLibrary *library) {
    if (library->count == 0) {
        printf("No songs in the library.\n");
        return;
    }
    
    printf("\n=== List of Songs ===\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. Title: %s, Artist: %s\n", i + 1, library->songs[i].title, library->songs[i].artist);
    }
    printf("======================\n");
}

void deleteSong(MusicLibrary *library) {
    if (library->count == 0) {
        printf("No songs to delete.\n");
        return;
    }

    int index;
    viewSongs(library);
    printf("Enter the song number to delete: ");
    scanf("%d", &index);
    
    if (index < 1 || index > library->count) {
        printf("Invalid song number!\n");
        return;
    } else {
        for (int i = index - 1; i < library->count - 1; i++) {
            library->songs[i] = library->songs[i + 1]; // Shift songs left
        }
        library->count--;
        printf("Song deleted successfully!\n");
    }
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}