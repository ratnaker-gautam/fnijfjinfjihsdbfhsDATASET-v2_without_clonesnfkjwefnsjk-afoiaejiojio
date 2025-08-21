//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_NUM_THREADS 10
#define MAX_NUM_SONGS 100

// Global variables
pthread_mutex_t lock;
int num_songs = 0;

// Thread function to add a song to the library
void* add_song_thread(void* arg) {
    int song_id = *((int*)arg);

    pthread_mutex_lock(&lock);

    // Increment the number of songs in the library
    num_songs++;

    // Print the song ID
    printf("Song %d added to the library\n", song_id);

    pthread_mutex_unlock(&lock);

    return NULL;
}

// Thread function to remove a song from the library
void* remove_song_thread(void* arg) {
    int song_id = *((int*)arg);

    pthread_mutex_lock(&lock);

    // Decrement the number of songs in the library
    num_songs--;

    // Print the song ID
    printf("Song %d removed from the library\n", song_id);

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    pthread_t threads[MAX_NUM_THREADS];

    // Initialize the lock
    pthread_mutex_init(&lock, NULL);

    // Create threads
    int song_ids[MAX_NUM_SONGS];
    for (int i = 0; i < MAX_NUM_THREADS; i++) {
        song_ids[i] = rand() % MAX_NUM_SONGS;
        pthread_create(&threads[i], NULL, add_song_thread, &song_ids[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < MAX_NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Free lock
    pthread_mutex_destroy(&lock);

    return 0;
}