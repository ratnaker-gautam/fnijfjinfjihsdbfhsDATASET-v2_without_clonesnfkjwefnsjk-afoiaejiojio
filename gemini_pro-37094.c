//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Mutex to protect shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to signal when new data is available
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Buffer to store diary entries
#define BUFFER_SIZE 10
char buffer[BUFFER_SIZE][100];
int num_entries = 0;

// Function to add a diary entry to the buffer
void add_entry(char *entry) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Add the entry to the buffer
    strcpy(buffer[num_entries], entry);
    num_entries++;

    // Signal that new data is available
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);
}

// Function to get a diary entry from the buffer
char *get_entry() {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait until new data is available
    while (num_entries == 0) {
        pthread_cond_wait(&cond, &mutex);
    }

    // Get the next entry from the buffer
    char *entry = buffer[0];

    // Remove the entry from the buffer
    for (int i = 0; i < num_entries - 1; i++) {
        strcpy(buffer[i], buffer[i + 1]);
    }
    num_entries--;

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return entry;
}

// Function to run the diary thread
void *diary_thread(void *arg) {
    // Get the current time
    time_t now = time(NULL);

    // Create a diary entry
    char entry[100];
    strftime(entry, sizeof(entry), "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcat(entry, ": ");
    strcat(entry, (char *)arg);

    // Add the entry to the buffer
    add_entry(entry);

    return NULL;
}

int main() {
    // Create a thread to run the diary
    pthread_t thread;
    pthread_create(&thread, NULL, diary_thread, "This is a diary entry.");

    // Get the diary entry from the buffer
    char *entry = get_entry();

    // Print the diary entry
    printf("%s\n", entry);

    return 0;
}