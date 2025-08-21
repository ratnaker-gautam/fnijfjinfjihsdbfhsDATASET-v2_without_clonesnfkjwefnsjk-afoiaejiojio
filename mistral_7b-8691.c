//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SONGS 100
#define SONG_NAME_SIZE 50
#define ARTIST_NAME_SIZE 30

typedef struct Song {
    char name[SONG_NAME_SIZE];
    char artist[ARTIST_NAME_SIZE];
    int play_count;
} Song;

Song library[MAX_SONGS];
int current_song = 0;

void add_song(const char* name, const char* artist) {
    if (current_song >= MAX_SONGS) {
        printf("Library is full.\n");
        return;
    }

    strcpy(library[current_song].name, name);
    strcpy(library[current_song].artist, artist);
    library[current_song].play_count = 0;

    printf("Song '%s' by '%s' added to the library.\n", name, artist);
    current_song++;
}

void play_song() {
    if (current_song >= MAX_SONGS || library[current_song].play_count > 10) {
        printf("Invalid song.\n");
        return;
    }

    library[current_song].play_count++;
    printf("Playing '%s' by '%s'.\n", library[current_song].name, library[current_song].artist);
}

void list_songs() {
    for (int i = 0; i < current_song; i++) {
        printf("%d. %s - %s [Played %d times]\n", i+1, library[i].name, library[i].artist, library[i].play_count);
    }
}

int main() {
    add_song("Moonlight Sonata", "Beethoven");
    add_song("Mozart's Symphony No. 40", "Mozart");
    add_song("Rhapsody in Blue", "Gershwin");

    list_songs();

    for (int i = 0; i < 5; i++) {
        play_song();
    }

    list_songs();

    return 0;
}