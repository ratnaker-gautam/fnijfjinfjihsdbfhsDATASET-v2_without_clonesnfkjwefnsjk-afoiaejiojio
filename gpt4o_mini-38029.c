//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_TITLE 100
#define MAX_ARTIST 100

typedef struct Song {
    char title[MAX_TITLE];
    char artist[MAX_ARTIST];
} Song;

typedef struct MusicLibrary {
    Song songs[MAX_SONGS];
    int count;
} MusicLibrary;

// Function declarations
void addSong(MusicLibrary* library);
void viewSongs(const MusicLibrary* library);
void searchSong(const MusicLibrary* library);
void displayMenu();

int main() {
    MusicLibrary library = {{0}, 0}; // Initialize the library
    int choice;
    
    while (1) {
        displayMenu();
        printf("O Fair one, choose thy fate (1-4): ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addSong(&library);
                break;
            case 2:
                viewSongs(&library);
                break;
            case 3:
                searchSong(&library);
                break;
            case 4:
                printf("Parting is such sweet sorrow, goodbye!\n");
                exit(0);
            default:
                printf("Thou hath chosen unwisely, try again.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n** Music Library Management System **\n");
    printf("1. Add a new song to the collection\n");
    printf("2. View all songs in the library\n");
    printf("3. Search for a song by title\n");
    printf("4. Exit\n");
}

void addSong(MusicLibrary* library) {
    if (library->count >= MAX_SONGS) {
        printf("Lo! The library is full, cannot add more songs.\n");
        return;
    }
    
    printf("Enter the title of thy song: ");
    getchar(); // Clear input buffer
    fgets(library->songs[library->count].title, MAX_TITLE, stdin);
    library->songs[library->count].title[strcspn(library->songs[library->count].title, "\n")] = 0; // Remove newline
    
    printf("Enter the artist of thy song: ");
    fgets(library->songs[library->count].artist, MAX_ARTIST, stdin);
    library->songs[library->count].artist[strcspn(library->songs[library->count].artist, "\n")] = 0; // Remove newline
    
    library->count++;
    printf("A new song hath been added to the library, like love at first sight.\n");
}

void viewSongs(const MusicLibrary* library) {
    if (library->count == 0) {
        printf("Alas, the library is empty; no songs to sing.\n");
        return;
    }
    
    printf("\n** Songs in the library **\n");
    for (int i = 0; i < library->count; ++i) {
        printf("%d. %s by %s\n", i + 1, library->songs[i].title, library->songs[i].artist);
    }
}

void searchSong(const MusicLibrary* library) {
    char title[MAX_TITLE];
    printf("What song dost thou seek? (Enter title): ");
    getchar(); // Clear input buffer
    fgets(title, MAX_TITLE, stdin);
    title[strcspn(title, "\n")] = 0; // Remove newline
    
    int found = 0;
    for (int i = 0; i < library->count; ++i) {
        if (strcasecmp(library->songs[i].title, title) == 0) {
            printf("Thy song hath been found: %s by %s\n", library->songs[i].title, library->songs[i].artist);
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Alas, thy song is lost to the void.\n");
    }
}