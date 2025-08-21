//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

struct song {
    char title[50];
    char artist[50];
    int duration;
};

void add_song(struct song* library, int num_songs, char* title, char* artist, int duration) {
    if (num_songs >= MAX_SONGS) {
        printf("Library is full!\n");
        return;
    }

    strcpy(library[num_songs].title, title);
    strcpy(library[num_songs].artist, artist);
    library[num_songs].duration = duration;

    num_songs++;
}

void remove_song(struct song* library, int num_songs, int index) {
    if (index >= num_songs) {
        printf("Invalid song index!\n");
        return;
    }

    num_songs--;

    for (int i = index; i < num_songs; i++) {
        strcpy(library[i].title, library[i+1].title);
        strcpy(library[i].artist, library[i+1].artist);
        library[i].duration = library[i+1].duration;
    }
}

void play_song(struct song* library, int num_songs, int index) {
    if (index >= num_songs) {
        printf("Invalid song index!\n");
        return;
    }

    printf("Playing %s by %s (%d seconds)\n", library[index].title, library[index].artist, library[index].duration);
}

void print_library(struct song* library, int num_songs) {
    printf("Library:\n");

    for (int i = 0; i < num_songs; i++) {
        printf("%d. %s by %s (%d seconds)\n", i+1, library[i].title, library[i].artist, library[i].duration);
    }
}

int main() {
    struct song library[MAX_SONGS];
    int num_songs = 0;

    add_song(library, num_songs, "Bohemian Rhapsody", "Queen", 240);
    add_song(library, num_songs, "Stairway to Heaven", "Led Zeppelin", 540);
    add_song(library, num_songs, "Hotel California", "Eagles", 360);

    print_library(library, num_songs);

    play_song(library, num_songs, 0);

    remove_song(library, num_songs, 1);

    print_library(library, num_songs);

    return 0;
}