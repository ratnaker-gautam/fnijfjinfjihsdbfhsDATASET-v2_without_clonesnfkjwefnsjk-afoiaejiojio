//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

struct song {
    char title[50];
    char artist[50];
    int duration;
};

void add_song(struct song *library[], int *count) {
    printf("Enter song title: ");
    scanf("%s", (*library)[*count].title);
    printf("Enter artist name: ");
    scanf("%s", (*library)[*count].artist);
    printf("Enter song duration in seconds: ");
    scanf("%d", &(*library)[*count].duration);
    (*count)++;
}

void display_library(struct song library[], int count) {
    printf("Library contains %d songs:\n", count);
    for (int i = 0; i < count; i++) {
        printf("%s by %s (%d seconds)\n", library[i].title, library[i].artist, library[i].duration);
    }
}

void sort_library(struct song library[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (library[i].duration > library[j].duration) {
                struct song temp = library[i];
                library[i] = library[j];
                library[j] = temp;
            }
        }
    }
}

int main() {
    struct song library[MAX_SONGS];
    int count = 0;

    add_song(library, &count);
    add_song(library, &count);
    add_song(library, &count);

    display_library(library, count);

    sort_library(library, count);

    display_library(library, count);

    return 0;
}