//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define KEY_SIZE 25

typedef struct {
    char key[KEY_SIZE];
    int value;
} MusicElement;

typedef struct {
    MusicElement elements[MAX_SIZE];
    int size;
} MusicLibrary;

void print_library(MusicLibrary library) {
    printf("Current Music Library:\n");
    for (int i = 0; i < library.size; ++i) {
        printf("%s: %d\n", library.elements[i].key, library.elements[i].value);
    }
}

void add_song_to_library(MusicLibrary *library, const char *key, int value) {
    if (library->size == MAX_SIZE) {
        printf("Music Library is full.\n");
        return;
    }
    strcpy(library->elements[library->size].key, key);
    library->elements[library->size].value = value;
    library->size++;
}

void remove_song_from_library(MusicLibrary *library, const char *key) {
    int index = -1;
    for (int i = 0; i < library->size; ++i) {
        if (strcmp(library->elements[i].key, key) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Song not found in the library.\n");
        return;
    }
    for (int i = index; i < library->size - 1; ++i) {
        library->elements[i] = library->elements[i + 1];
    }
    library->size--;
}

int search_song_in_library(MusicLibrary library, const char *key) {
    for (int i = 0; i < library.size; ++i) {
        if (strcmp(library.elements[i].key, key) == 0) {
            return library.elements[i].value;
        }
    }
    return -1;
}

int main() {
    MusicLibrary library = {0};
    char key[KEY_SIZE];
    int value, search_result;

    add_song_to_library(&library, "Beethoven Symphony No. 5", 245);
    add_song_to_library(&library, "Mozart Symphony No. 40", 210);
    add_song_to_library(&library, "Bach Goldberg Variations", 190);
    add_song_to_library(&library, "Mendelssohn Symphony No. 4", 220);
    add_song_to_library(&library, "Schubert Winterreise", 250);

    print_library(library);

    printf("Enter the key of a song to search its value: ");
    scanf("%s", key);

    search_result = search_song_in_library(library, key);
    if (search_result != -1) {
        printf("The value of %s is %d.\n", key, search_result);
    } else {
        printf("Song not found.\n");
    }

    printf("Enter the key of a song to remove it: ");
    scanf("%s", key);

    remove_song_from_library(&library, key);
    print_library(library);

    return 0;
}