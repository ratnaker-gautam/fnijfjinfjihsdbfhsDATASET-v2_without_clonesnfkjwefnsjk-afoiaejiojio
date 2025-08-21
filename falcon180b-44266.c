//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_SONGS 1000
#define MAX_THREADS 10

typedef struct {
    char title[100];
    char artist[100];
    int duration;
} Song;

Song library[MAX_SONGS];
int num_songs = 0;

void add_song(char* title, char* artist, int duration) {
    if (num_songs >= MAX_SONGS) {
        printf("Library is full.\n");
        return;
    }
    strcpy(library[num_songs].title, title);
    strcpy(library[num_songs].artist, artist);
    library[num_songs].duration = duration;
    num_songs++;
}

void* play_song(void* arg) {
    int id = *(int*) arg;
    Song* song = &library[id];
    printf("Playing %s by %s (%d seconds)\n", song->title, song->artist, song->duration);
    sleep(song->duration);
    printf("Finished playing %s\n", song->title);
}

int main() {
    add_song("Bohemian Rhapsody", "Queen", 240);
    add_song("Stairway to Heaven", "Led Zeppelin", 540);
    add_song("November Rain", "Guns N' Roses", 420);

    pthread_t threads[MAX_THREADS];
    int i;

    for (i = 0; i < num_songs; i++) {
        pthread_create(&threads[i], NULL, play_song, (void*) &i);
    }

    for (i = 0; i < num_songs; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}