//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of songs in the library
#define MAX_SONGS 100

// Define the structure of a song
typedef struct song {
  char title[50];
  char artist[50];
  int year;
} song_t;

// Define the structure of the library
typedef struct library {
  song_t songs[MAX_SONGS];
  int num_songs;
} library_t;

// Define the mutex for the library
pthread_mutex_t library_mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the thread function
void *thread_function(void *arg) {
  // Get the library from the argument
  library_t *library = (library_t *)arg;

  // Lock the library mutex
  pthread_mutex_lock(&library_mutex);

  // Add a song to the library
  strcpy(library->songs[library->num_songs].title, "New Song");
  strcpy(library->songs[library->num_songs].artist, "New Artist");
  library->songs[library->num_songs].year = 2023;
  library->num_songs++;

  // Unlock the library mutex
  pthread_mutex_unlock(&library_mutex);

  return NULL;
}

// Main function
int main() {
  // Create the library
  library_t library;
  library.num_songs = 0;

  // Create the threads
  pthread_t threads[10];
  for (int i = 0; i < 10; i++) {
    pthread_create(&threads[i], NULL, thread_function, &library);
  }

  // Join the threads
  for (int i = 0; i < 10; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the library
  for (int i = 0; i < library.num_songs; i++) {
    printf("%s by %s (%d)\n", library.songs[i].title, library.songs[i].artist, library.songs[i].year);
  }

  return 0;
}