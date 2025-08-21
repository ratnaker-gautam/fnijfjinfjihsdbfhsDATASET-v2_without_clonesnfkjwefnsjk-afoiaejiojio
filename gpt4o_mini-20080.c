//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC 100
#define MAX_TITLE_LEN 50
#define MAX_ARTIST_LEN 50

typedef struct {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
    int year;
} Music;

typedef struct {
    Music collection[MAX_MUSIC];
    int count;
} MusicLibrary;

void initLibrary(MusicLibrary *library) {
    library->count = 0;
}

void addMusic(MusicLibrary *library, const char *title, const char *artist, int year) {
    if (library->count < MAX_MUSIC) {
        strcpy(library->collection[library->count].title, title);
        strcpy(library->collection[library->count].artist, artist);
        library->collection[library->count].year = year;
        library->count++;
        printf("Music added: %s by %s (%d)\n", title, artist, year);
    } else {
        printf("Library is full! Cannot add more music.\n");
    }
}

void displayMusic(const MusicLibrary *library) {
    if (library->count == 0) {
        printf("Your music library is currently empty.\n");
        return;
    }
    
    printf("Music Library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s (%d)\n", i + 1, library->collection[i].title, library->collection[i].artist, library->collection[i].year);
    }
}

void searchMusic(const MusicLibrary *library, const char *searchTerm) {
    int found = 0;
    printf("Search Results for '%s':\n", searchTerm);
    for (int i = 0; i < library->count; i++) {
        if (strstr(library->collection[i].title, searchTerm) || strstr(library->collection[i].artist, searchTerm)) {
            printf("%d. %s by %s (%d)\n", i + 1, library->collection[i].title, library->collection[i].artist, library->collection[i].year);
            found = 1;
        }
    }
    if (!found) {
        printf("No results found.\n");
    }
}

void saveLibrary(const MusicLibrary *library) {
    FILE *file = fopen("music_library.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < library->count; i++) {
        fprintf(file, "%s|%s|%d\n", library->collection[i].title, library->collection[i].artist, library->collection[i].year);
    }
    fclose(file);
    printf("Library saved to music_library.txt\n");
}

void loadLibrary(MusicLibrary *library) {
    FILE *file = fopen("music_library.txt", "r");
    if (file == NULL) {
        printf("No saved library found.\n");
        return;
    }
    
    initLibrary(library);
    while (!feof(file)) {
        Music music;
        fscanf(file, "%49[^|]|%49[^|]|%d\n", music.title, music.artist, &music.year);
        addMusic(library, music.title, music.artist, music.year);
    }
    fclose(file);
    printf("Library loaded.\n");
}

void clearLibrary(MusicLibrary *library) {
    initLibrary(library);
    printf("Music library cleared.\n");
}

int main() {
    MusicLibrary myLibrary;
    initLibrary(&myLibrary);

    int choice;
    char title[MAX_TITLE_LEN], artist[MAX_ARTIST_LEN];
    int year;

    do {
        printf("\n=== Music Library Management System ===\n");
        printf("1. Add Music\n");
        printf("2. Display Music\n");
        printf("3. Search Music\n");
        printf("4. Save Library\n");
        printf("5. Load Library\n");
        printf("6. Clear Library\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter music title: ");
                scanf(" %[^\n]", title);
                printf("Enter artist: ");
                scanf(" %[^\n]", artist);
                printf("Enter release year: ");
                scanf("%d", &year);
                addMusic(&myLibrary, title, artist, year);
                break;
            case 2:
                displayMusic(&myLibrary);
                break;
            case 3:
                printf("Enter search term: ");
                scanf(" %[^\n]", title);
                searchMusic(&myLibrary, title);
                break;
            case 4:
                saveLibrary(&myLibrary);
                break;
            case 5:
                loadLibrary(&myLibrary);
                break;
            case 6:
                clearLibrary(&myLibrary);
                break;
            case 0:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid option, please choose again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}