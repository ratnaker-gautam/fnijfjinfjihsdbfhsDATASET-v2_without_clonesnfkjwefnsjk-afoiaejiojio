//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_TITLE 100
#define MAX_ARTIST 100
#define MAX_ALBUM 100
#define MAX_DURATION 10

typedef struct {
    char title[MAX_TITLE];
    char artist[MAX_ARTIST];
    char album[MAX_ALBUM];
    char duration[MAX_DURATION];
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int count;
} MusicLibrary;

void initializeLibrary(MusicLibrary *library) {
    library->count = 0;
    printf("Welcome to your peaceful Music Library.\n");
}

void addSong(MusicLibrary *library) {
    if (library->count < MAX_SONGS) {
        printf("Enter song title: ");
        getchar();  // To consume the newline character left by previous input
        fgets(library->songs[library->count].title, MAX_TITLE, stdin);
        library->songs[library->count].title[strcspn(library->songs[library->count].title, "\n")] = 0; // Remove newline

        printf("Enter artist: ");
        fgets(library->songs[library->count].artist, MAX_ARTIST, stdin);
        library->songs[library->count].artist[strcspn(library->songs[library->count].artist, "\n")] = 0;

        printf("Enter album: ");
        fgets(library->songs[library->count].album, MAX_ALBUM, stdin);
        library->songs[library->count].album[strcspn(library->songs[library->count].album, "\n")] = 0;

        printf("Enter duration (mm:ss): ");
        fgets(library->songs[library->count].duration, MAX_DURATION, stdin);
        library->songs[library->count].duration[strcspn(library->songs[library->count].duration, "\n")] = 0;

        library->count++;
        printf("Song added successfully!\n");
    } else {
        printf("Music library is full!\n");
    }
}

void displaySongs(const MusicLibrary *library) {
    if (library->count == 0) {
        printf("Your music library is empty.\n");
        return;
    }
    
    printf("\nYour Music Library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("Song %d:\n", i + 1);
        printf("Title: %s\n", library->songs[i].title);
        printf("Artist: %s\n", library->songs[i].artist);
        printf("Album: %s\n", library->songs[i].album);
        printf("Duration: %s\n", library->songs[i].duration);
        printf("------------------------\n");
    }
}

void searchSong(const MusicLibrary *library) {
    char searchTitle[MAX_TITLE];
    printf("Enter the title of the song to search: ");
    getchar();  // To consume the newline character left by previous input
    fgets(searchTitle, MAX_TITLE, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < library->count; i++) {
        if (strcasecmp(library->songs[i].title, searchTitle) == 0) {
            printf("Found Song:\n");
            printf("Title: %s\n", library->songs[i].title);
            printf("Artist: %s\n", library->songs[i].artist);
            printf("Album: %s\n", library->songs[i].album);
            printf("Duration: %s\n", library->songs[i].duration);
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Song not found in the library.\n");
    }
}

int main() {
    MusicLibrary library;
    initializeLibrary(&library);

    int choice;
    do {
        printf("\nMenu:\n");
        printf("1. Add Song\n");
        printf("2. Display Songs\n");
        printf("3. Search Song\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addSong(&library);
                break;
            case 2:
                displaySongs(&library);
                break;
            case 3:
                searchSong(&library);
                break;
            case 4:
                printf("Exiting the peaceful Music Library. Enjoy your day!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }        
    } while (choice != 4);
    
    return 0;
}