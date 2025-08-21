//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define TITLE_LENGTH 100
#define ARTIST_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int count;
} MusicLibrary;

// Function prototypes
void initializeLibrary(MusicLibrary* library);
void addSong(MusicLibrary* library);
void viewSongs(MusicLibrary* library);
void deleteSong(MusicLibrary* library);
void displayMenu();

int main() {
    MusicLibrary library;
    initializeLibrary(&library);
    
    int choice;
    do {
        displayMenu();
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
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
    
    return 0;
}

void initializeLibrary(MusicLibrary* library) {
    library->count = 0;
}

void addSong(MusicLibrary* library) {
    if (library->count >= MAX_SONGS) {
        printf("Music library is full. Cannot add more songs.\n");
        return;
    }
    printf("Enter song title: ");
    getchar();  // Consume the newline character left by previous input
    fgets(library->songs[library->count].title, TITLE_LENGTH, stdin);
    library->songs[library->count].title[strcspn(library->songs[library->count].title, "\n")] = 0; // Remove newline

    printf("Enter artist name: ");
    fgets(library->songs[library->count].artist, ARTIST_LENGTH, stdin);
    library->songs[library->count].artist[strcspn(library->songs[library->count].artist, "\n")] = 0; // Remove newline

    library->count++;
    printf("Song added successfully!\n");
}

void viewSongs(MusicLibrary* library) {
    if (library->count == 0) {
        printf("No songs in the library.\n");
    } else {
        printf("Songs in the library:\n");
        for (int i = 0; i < library->count; i++) {
            printf("%d. Title: %s, Artist: %s\n", i + 1, library->songs[i].title, library->songs[i].artist);
        }
    }
}

void deleteSong(MusicLibrary* library) {
    if (library->count == 0) {
        printf("No songs in the library to delete.\n");
        return;
    }
    int index;
    printf("Enter the number of the song to delete (1 to %d): ", library->count);
    scanf("%d", &index);
    
    if (index < 1 || index > library->count) {
        printf("Invalid number. Please try again.\n");
    } else {
        index--;  // Adjust for zero-based indexing
        for (int i = index; i < library->count - 1; i++) {
            library->songs[i] = library->songs[i + 1];
        }
        library->count--;
        printf("Song deleted successfully!\n");
    }
}

void displayMenu() {
    printf("\nMusic Library Management System\n");
    printf("1. Add Song\n");
    printf("2. View Songs\n");
    printf("3. Delete Song\n");
    printf("4. Exit\n");
}