//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

struct MusicLibrary {
    char artist[MAX_LENGTH];
    char title[MAX_LENGTH];
    char genre[MAX_LENGTH];
    int year;
    float price;
};

struct MusicLibrary* createMusicLibrary(char artist[], char title[], char genre[], int year, float price) {
    struct MusicLibrary* library = (struct MusicLibrary*)malloc(sizeof(struct MusicLibrary));
    if (library == NULL) {
        fprintf(stderr, "Failed to allocate memory for music library.\n");
        exit(EXIT_FAILURE);
    }

    strncpy(library->artist, artist, MAX_LENGTH);
    strncpy(library->title, title, MAX_LENGTH);
    strncpy(library->genre, genre, MAX_LENGTH);
    library->year = year;
    library->price = price;

    return library;
}

void addMusicLibrary(struct MusicLibrary* library, struct MusicLibrary* newLibrary) {
    if (library == NULL || newLibrary == NULL) {
        fprintf(stderr, "Invalid music library pointer.\n");
        return;
    }

    library->artist[MAX_LENGTH] = '\0';
    library->title[MAX_LENGTH] = '\0';
    library->genre[MAX_LENGTH] = '\0';
    library->year = 0;
    library->price = 0.0;

    strcat(library->artist, newLibrary->artist);
    strcat(library->artist, ", ");
    strcat(library->artist, newLibrary->artist);

    strcat(library->title, newLibrary->title);
    strcat(library->title, ", ");
    strcat(library->title, newLibrary->title);

    strcat(library->genre, newLibrary->genre);
    strcat(library->genre, ", ");
    strcat(library->genre, newLibrary->genre);

    library->year = newLibrary->year;
    library->price += newLibrary->price;
}

void displayMusicLibrary(struct MusicLibrary* library) {
    if (library == NULL) {
        fprintf(stderr, "Invalid music library pointer.\n");
        return;
    }

    printf("Artist: %s\n", library->artist);
    printf("Title: %s\n", library->title);
    printf("Genre: %s\n", library->genre);
    printf("Year: %d\n", library->year);
    printf("Price: %.2f\n", library->price);
}

int main() {
    struct MusicLibrary* library1 = createMusicLibrary("The Beatles", "Help!", "Pop", 1965, 7.99);
    struct MusicLibrary* library2 = createMusicLibrary("The Rolling Stones", "Paint It Black", "Rock", 1966, 9.99);
    struct MusicLibrary* library3 = createMusicLibrary("The Who", "My Generation", "Rock", 1965, 8.99);

    addMusicLibrary(library1, library2);
    addMusicLibrary(library1, library3);

    displayMusicLibrary(library1);

    free(library1);
    free(library2);
    free(library3);

    return 0;
}