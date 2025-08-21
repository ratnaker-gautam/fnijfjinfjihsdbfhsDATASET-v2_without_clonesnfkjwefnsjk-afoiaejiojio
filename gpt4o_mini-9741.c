//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define TITLE_LENGTH 50
#define ARTIST_LENGTH 50
#define ALBUM_LENGTH 50

typedef struct {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
    char album[ALBUM_LENGTH];
} Song;

void addSong(Song *library, int *count);
void viewSongs(Song *library, int count);
void searchSongs(Song *library, int count);
void saveLibrary(Song *library, int count);
void loadLibrary(Song *library, int *count);

int main() {
    Song library[MAX_SONGS];
    int count = 0;
    int choice;

    loadLibrary(library, &count);

    do {
        printf("\n=== Music Library Management System ===\n");
        printf("1. Add Song\n");
        printf("2. View Songs\n");
        printf("3. Search Songs\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // consume newline character

        switch (choice) {
            case 1:
                addSong(library, &count);
                break;
            case 2:
                viewSongs(library, count);
                break;
            case 3:
                searchSongs(library, count);
                break;
            case 4:
                saveLibrary(library, count);
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void addSong(Song *library, int *count) {
    if (*count >= MAX_SONGS) {
        printf("Library is full! Cannot add more songs.\n");
        return;
    }
    printf("Enter title: ");
    fgets(library[*count].title, TITLE_LENGTH, stdin);
    library[*count].title[strcspn(library[*count].title, "\n")] = 0; // remove newline

    printf("Enter artist: ");
    fgets(library[*count].artist, ARTIST_LENGTH, stdin);
    library[*count].artist[strcspn(library[*count].artist, "\n")] = 0;

    printf("Enter album: ");
    fgets(library[*count].album, ALBUM_LENGTH, stdin);
    library[*count].album[strcspn(library[*count].album, "\n")] = 0;

    (*count)++;
    printf("Song added successfully!\n");
}

void viewSongs(Song *library, int count) {
    if (count == 0) {
        printf("No songs in the library.\n");
        return;
    }
    printf("\n=== Song Library ===\n");
    for (int i = 0; i < count; i++) {
        printf("Song %d:\n", i + 1);
        printf("  Title: %s\n", library[i].title);
        printf("  Artist: %s\n", library[i].artist);
        printf("  Album: %s\n", library[i].album);
    }
}

void searchSongs(Song *library, int count) {
    char searchTitle[TITLE_LENGTH];
    printf("Enter song title to search: ");
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(library[i].title, searchTitle) != NULL) {
            printf("Found Song:\n");
            printf("  Title: %s\n", library[i].title);
            printf("  Artist: %s\n", library[i].artist);
            printf("  Album: %s\n", library[i].album);
            found = 1;
        }
    }
    if (!found) {
        printf("No songs found with title '%s'.\n", searchTitle);
    }
}

void saveLibrary(Song *library, int count) {
    FILE *file = fopen("music_library.txt", "w");
    if (file == NULL) {
        printf("Error saving library!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s;%s;%s\n", library[i].title, library[i].artist, library[i].album);
    }
    fclose(file);
    printf("Library saved successfully!\n");
}

void loadLibrary(Song *library, int *count) {
    FILE *file = fopen("music_library.txt", "r");
    if (file == NULL) {
        return;  // No previous library exists
    }
    while (fscanf(file, "%49[^;];%49[^;];%49[^\n]\n", library[*count].title, library[*count].artist, library[*count].album) != EOF) {
        (*count)++;
    }
    fclose(file);
}