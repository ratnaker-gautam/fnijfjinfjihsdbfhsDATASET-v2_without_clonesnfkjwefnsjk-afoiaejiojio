//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Paranoid Macros
#define PARANOID_ASSERT(expr) do { if (!(expr)) { fprintf(stderr, "Paranoid Assertion Failed: %s\n", #expr); abort(); } } while (0)
#define PARANOID_MALLOC(ptr, size) do { ptr = malloc(size); PARANOID_ASSERT(ptr); } while (0)
#define PARANOID_FREE(ptr) do { free(ptr); ptr = NULL; } while (0)
#define PARANOID_STRDUP(dest, src) do { dest = strdup(src); PARANOID_ASSERT(dest); } while (0)

// Library Management System Structures
typedef struct Song {
    char *title;
    char *artist;
    int year;
    struct Song *next;
} Song;

typedef struct Library {
    Song *head;
    int num_songs;
} Library;

// Library Management System Functions
void add_song(Library *library, char *title, char *artist, int year) {
    Song *new_song;
    PARANOID_MALLOC(new_song, sizeof(Song));
    PARANOID_STRDUP(new_song->title, title);
    PARANOID_STRDUP(new_song->artist, artist);
    new_song->year = year;
    new_song->next = library->head;
    library->head = new_song;
    library->num_songs++;
}

void print_library(Library *library) {
    Song *song;
    for (song = library->head; song; song = song->next) {
        printf("%s - %s (%d)\n", song->title, song->artist, song->year);
    }
}

void free_library(Library *library) {
    Song *song, *next_song;
    for (song = library->head; song; song = next_song) {
        next_song = song->next;
        PARANOID_FREE(song->title);
        PARANOID_FREE(song->artist);
        PARANOID_FREE(song);
    }
    library->head = NULL;
    library->num_songs = 0;
}

// Main Function
int main() {
    Library library;
    library.head = NULL;
    library.num_songs = 0;

    // Add some songs to the library
    add_song(&library, "Paranoid Android", "Radiohead", 1997);
    add_song(&library, "Creep", "Radiohead", 1992);
    add_song(&library, "Karma Police", "Radiohead", 1997);

    // Print the library
    print_library(&library);

    // Free the library
    free_library(&library);

    return 0;
}