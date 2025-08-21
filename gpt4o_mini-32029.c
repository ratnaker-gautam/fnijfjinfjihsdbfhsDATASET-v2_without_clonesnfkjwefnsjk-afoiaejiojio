//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100
#define TITLE_LENGTH 50
#define ARTIST_LENGTH 50

typedef struct {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
    int year;
} Song;

void add_song(Song *library, int *count) {
    if (*count >= MAX_SONGS) {
        printf("Library is full! Cannot add more songs.\n");
        return;
    }

    printf("Enter song title: ");
    scanf(" %[^\n]", library[*count].title);
    printf("Enter artist name: ");
    scanf(" %[^\n]", library[*count].artist);
    printf("Enter release year: ");
    scanf("%d", &library[*count].year);

    (*count)++;
    printf("Song added successfully!\n");
}

void view_songs(Song *library, int count) {
    if (count == 0) {
        printf("No songs in the library!\n");
        return;
    }

    printf("\n*** Music Library ***\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s by %s (%d)\n", i + 1, library[i].title, library[i].artist, library[i].year);
    }
}

void search_song(Song *library, int count) {
    char search_title[TITLE_LENGTH];
    printf("Enter song title to search: ");
    scanf(" %[^\n]", search_title);

    for (int i = 0; i < count; i++) {
        if (strcasecmp(library[i].title, search_title) == 0) {
            printf("Found: %s by %s (%d)\n", library[i].title, library[i].artist, library[i].year);
            return;
        }
    }
    printf("Song not found!\n");
}

void delete_song(Song *library, int *count) {
    int index;
    printf("Enter the index of the song to delete: ");
    scanf("%d", &index);
    index--; // Adjust for 0-based index

    if (index < 0 || index >= *count) {
        printf("Invalid index!\n");
        return;
    }

    for (int i = index; i < *count - 1; i++) {
        library[i] = library[i + 1];
    }
    (*count)--;
    printf("Song deleted successfully!\n");
}

void save_library(Song *library, int count) {
    FILE *file = fopen("music_library.txt", "w");
    if (!file) {
        printf("Could not open file for writing!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s;%s;%d\n", library[i].title, library[i].artist, library[i].year);
    }
    fclose(file);
    printf("Library saved successfully!\n");
}

void load_library(Song *library, int *count) {
    FILE *file = fopen("music_library.txt", "r");
    if (!file) {
        printf("No existing library found!\n");
        return;
    }

    while (fscanf(file, " %49[^;];%49[^;];%d", library[*count].title, library[*count].artist, &library[*count].year) != EOF) {
        (*count)++;
    }
    fclose(file);
    printf("Library loaded successfully!\n");
}

int main() {
    Song library[MAX_SONGS];
    int count = 0;
    int choice;

    load_library(library, &count);

    do {
        printf("\n*** Music Library Management System ***\n");
        printf("1. Add Song\n");
        printf("2. View Songs\n");
        printf("3. Search Song\n");
        printf("4. Delete Song\n");
        printf("5. Save Library\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_song(library, &count);
                break;
            case 2:
                view_songs(library, count);
                break;
            case 3:
                search_song(library, count);
                break;
            case 4:
                delete_song(library, &count);
                break;
            case 5:
                save_library(library, count);
                break;
            case 6:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}