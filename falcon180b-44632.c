//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_SONGS 100
#define MAX_THREADS 10

typedef struct {
    char title[50];
    char artist[50];
    int duration;
} Song;

Song songs[MAX_SONGS];
int num_songs = 0;

void add_song(char* title, char* artist, int duration) {
    if (num_songs >= MAX_SONGS) {
        printf("Error: Cannot add more songs.\n");
        return;
    }

    strcpy(songs[num_songs].title, title);
    strcpy(songs[num_songs].artist, artist);
    songs[num_songs].duration = duration;

    num_songs++;
}

void search_song(char* title, pthread_t thread_id) {
    printf("Thread %lu searching for song '%s'...\n", thread_id, title);

    int i;
    for (i = 0; i < num_songs; i++) {
        if (strcmp(songs[i].title, title) == 0) {
            printf("Thread %lu found song '%s' by '%s' (duration: %d seconds).\n", thread_id, songs[i].title, songs[i].artist, songs[i].duration);
            pthread_exit(0);
        }
    }

    printf("Thread %lu did not find song '%s'.\n", thread_id, title);
    pthread_exit(1);
}

int main() {
    int i;
    for (i = 0; i < MAX_SONGS; i++) {
        add_song("Song ", "Artist ", i*10);
    }

    pthread_t threads[MAX_THREADS];

    int num_threads = 0;
    while (1) {
        printf("Enter title of song to search for or 'quit' to exit: ");
        scanf("%s", songs[num_songs].title);

        if (strcmp(songs[num_songs].title, "quit") == 0) {
            break;
        }

        printf("Enter number of threads to use for search (up to %d): ", MAX_THREADS);
        scanf("%d", &num_threads);

        int j;
        for (j = 0; j < num_threads; j++) {
            pthread_create(&threads[j], NULL, search_song, (void*)songs[num_songs].title);
        }

        for (j = 0; j < num_threads; j++) {
            pthread_join(threads[j], NULL);
        }

        num_songs++;
    }

    return 0;
}