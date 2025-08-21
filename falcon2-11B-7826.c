//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[100];
    int id;
    double price;
} Song;

typedef struct {
    char name[100];
    Song songs[100];
    int num_songs;
} Library;

void add_song(Library* lib, const char* name, const int id, const double price) {
    if (lib->num_songs >= 100) {
        printf("Library is full.\n");
        return;
    }

    lib->num_songs++;
    strcpy(lib->songs[lib->num_songs - 1].name, name);
    lib->songs[lib->num_songs - 1].id = id;
    lib->songs[lib->num_songs - 1].price = price;
}

void remove_song(Library* lib, const int index) {
    if (index < 0 || index >= lib->num_songs) {
        printf("Invalid song index.\n");
        return;
    }

    strcpy(lib->songs[index].name, "Empty");
    lib->songs[index].id = -1;
    lib->songs[index].price = 0;
    lib->num_songs--;
}

void search_song(Library* lib, const char* name) {
    for (int i = 0; i < lib->num_songs; i++) {
        if (strcmp(lib->songs[i].name, name) == 0) {
            printf("Song found: %s\n", lib->songs[i].name);
            printf("ID: %d\n", lib->songs[i].id);
            printf("Price: $%.2f\n", lib->songs[i].price);
            return;
        }
    }

    printf("Song not found.\n");
}

int main() {
    Library lib;
    strcpy(lib.songs[0].name, "Song 1");
    lib.songs[0].id = 1;
    lib.songs[0].price = 9.99;

    strcpy(lib.songs[1].name, "Song 2");
    lib.songs[1].id = 2;
    lib.songs[1].price = 14.99;

    add_song(&lib, "Song 3", 3, 7.99);
    remove_song(&lib, 1);
    search_song(&lib, "Song 3");

    return 0;
}