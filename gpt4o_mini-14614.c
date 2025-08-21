//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int count;
} MusicLibrary;

void initializeLibrary(MusicLibrary* library) {
    library->count = 0;
}

void addSong(MusicLibrary* library, const char* title, const char* artist) {
    if (library->count < MAX_SONGS) {
        strcpy(library->songs[library->count].title, title);
        strcpy(library->songs[library->count].artist, artist);
        library->count++;
        printf("Song added: %s by %s\n", title, artist);
    } else {
        printf("Library is full! Cannot add more songs.\n");
    }
}

void viewSongs(const MusicLibrary* library) {
    printf("\nMusic Library:\n");
    if (library->count == 0) {
        printf("No songs available.\n");
    } else {
        for (int i = 0; i < library->count; i++) {
            printf("%d. %s by %s\n", i + 1, library->songs[i].title, library->songs[i].artist);
        }
    }
}

void searchSong(const MusicLibrary* library, const char* query) {
    printf("\nSearch Results for '%s':\n", query);
    int found = 0;
    for (int i = 0; i < library->count; i++) {
        if (strstr(library->songs[i].title, query) != NULL || strstr(library->songs[i].artist, query) != NULL) {
            printf("%d. %s by %s\n", i + 1, library->songs[i].title, library->songs[i].artist);
            found = 1;
        }
    }
    if (!found) {
        printf("No songs found matching '%s'.\n", query);
    }
}

void showMenu() {
    printf("\nMusic Library Menu:\n");
    printf("1. Add a Song\n");
    printf("2. View All Songs\n");
    printf("3. Search for a Song\n");
    printf("4. Exit\n");
}

int main() {
    MusicLibrary library;
    initializeLibrary(&library);
    int choice;
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char query[200];

    while (1) {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // To consume the newline character

        switch (choice) {
            case 1:
                printf("Enter song title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = '\0'; // Remove newline character
                printf("Enter artist name: ");
                fgets(artist, MAX_ARTIST_LENGTH, stdin);
                artist[strcspn(artist, "\n")] = '\0'; // Remove newline character
                addSong(&library, title, artist);
                break;
            case 2:
                viewSongs(&library);
                break;
            case 3:
                printf("Enter title or artist to search: ");
                fgets(query, sizeof(query), stdin);
                query[strcspn(query, "\n")] = '\0'; // Remove newline character
                searchSong(&library, query);
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    return 0;
}