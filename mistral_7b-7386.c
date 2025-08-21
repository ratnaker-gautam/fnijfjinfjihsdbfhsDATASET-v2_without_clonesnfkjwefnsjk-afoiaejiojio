//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ALBUMS 100
#define ALBUM_SIZE 50

typedef struct {
    char title[ALBUM_SIZE];
    char artist[ALBUM_SIZE];
    char genre[ALBUM_SIZE];
    int release_year;
} Album;

typedef struct {
    Album albums[MAX_ALBUMS];
    int count;
} Library;

void add_album(Library *library, const char *title, const char *artist, const char *genre, int release_year) {
    if (library->count < MAX_ALBUMS) {
        strcpy(library->albums[library->count].title, title);
        strcpy(library->albums[library->count].artist, artist);
        strcpy(library->albums[library->count].genre, genre);
        library->albums[library->count].release_year = release_year;
        library->count++;
    } else {
        printf("Library is full.\n");
    }
}

void search_albums_by_genre(const Library *library, const char *genre) {
    int i;
    for (i = 0; i < library->count; i++) {
        if (strcmp(library->albums[i].genre, genre) == 0) {
            printf("Title: %s\n", library->albums[i].title);
            printf("Artist: %s\n", library->albums[i].artist);
            printf("Release Year: %d\n", library->albums[i].release_year);
            printf("\n");
        }
    }
    if (library->count == 0) {
        printf("No albums found with that genre.\n");
    }
}

int main() {
    Library library;
    char title[ALBUM_SIZE];
    char artist[ALBUM_SIZE];
    char genre[ALBUM_SIZE];
    int release_year;

    add_album(&library, "Calculus I", "John Doe", "Math", 2015);
    add_album(&library, "Calculus II", "Jane Doe", "Math", 2016);
    add_album(&library, "Linear Algebra", "John Doe", "Math", 2017);
    add_album(&library, "Discrete Mathematics", "Jane Doe", "Math", 2018);

    search_albums_by_genre(&library, "Math");

    return 0;
}