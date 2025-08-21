//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_SONGS 100
#define TITLE_LENGTH 100
#define ARTIST_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int count;
    pthread_mutex_t lock;
} MusicLibrary;

MusicLibrary library = {.count = 0, .lock = PTHREAD_MUTEX_INITIALIZER};

void* add_song(void* arg) {
    Song new_song = *(Song*)arg;
    pthread_mutex_lock(&library.lock);
    
    if (library.count < MAX_SONGS) {
        library.songs[library.count++] = new_song;
        printf("Added: %s by %s\n", new_song.title, new_song.artist);
    } else {
        printf("Library full! Cannot add %s by %s\n", new_song.title, new_song.artist);
    }
    
    pthread_mutex_unlock(&library.lock);
    return NULL;
}

void* list_songs(void* arg) {
    pthread_mutex_lock(&library.lock);
    
    printf("\nCurrent Music Library:\n");
    for (int i = 0; i < library.count; i++) {
        printf("Song %d: %s by %s\n", i + 1, library.songs[i].title, library.songs[i].artist);
    }
    
    pthread_mutex_unlock(&library.lock);
    return NULL;
}

void* delete_song(void* arg) {
    int index = *(int*)arg;
    pthread_mutex_lock(&library.lock);
    
    if (index >= 0 && index < library.count) {
        printf("Deleted: %s by %s\n", library.songs[index].title, library.songs[index].artist);
        for (int i = index; i < library.count - 1; i++) {
            library.songs[i] = library.songs[i + 1];
        }
        library.count--;
    } else {
        printf("Invalid index: %d\n", index);
    }
    
    pthread_mutex_unlock(&library.lock);
    return NULL;
}

int main() {
    pthread_t threads[10];
    Song song1 = {"Imagine", "John Lennon"};
    Song song2 = {"Bohemian Rhapsody", "Queen"};
    Song song3 = {"Stairway to Heaven", "Led Zeppelin"};
    
    // Adding songs to library
    pthread_create(&threads[0], NULL, add_song, &song1);
    pthread_create(&threads[1], NULL, add_song, &song2);
    pthread_create(&threads[2], NULL, add_song, &song3);
    
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Listing songs in library
    pthread_create(&threads[3], NULL, list_songs, NULL);
    pthread_join(threads[3], NULL);
    
    // Deleting a song
    int index_to_delete = 1; // deleting the 2nd song (Bohemian Rhapsody)
    pthread_create(&threads[4], NULL, delete_song, &index_to_delete);
    pthread_join(threads[4], NULL);
    
    // Listing songs again
    pthread_create(&threads[5], NULL, list_songs, NULL);
    pthread_join(threads[5], NULL);
    
    // Cleaning up
    pthread_mutex_destroy(&library.lock);
    return 0;
}