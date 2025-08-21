//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256
#define MAX_THREADS 5

char diary[MAX_ENTRIES][ENTRY_LENGTH];
int entry_count = 0;
pthread_mutex_t diary_mutex;

// Function to write to the diary
void* write_entry(void* arg) {
    char *new_entry = (char*) arg;
    
    pthread_mutex_lock(&diary_mutex);
    if (entry_count < MAX_ENTRIES) {
        strcpy(diary[entry_count], new_entry);
        printf("New entry added by thread %ld: %s\n", pthread_self(), new_entry);
        entry_count++;
    } else {
        printf("Diary is full! Cannot add more entries.\n");
    }
    pthread_mutex_unlock(&diary_mutex);
    
    return NULL;
}

// Function to read the diary
void* read_diary(void* arg) {
    pthread_mutex_lock(&diary_mutex);
    printf("Reading diary entries (thread %ld):\n", pthread_self());
    for (int i = 0; i < entry_count; i++) {
        printf("%d: %s", i + 1, diary[i]);
    }
    pthread_mutex_unlock(&diary_mutex);
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    pthread_mutex_init(&diary_mutex, NULL);
    
    const char *entries[] = {
        "Today was a good day.\n",
        "Learned about multi-threading in C.\n",
        "I went for a walk in the park.\n",
        "I want to start a new hobby.\n",
        "Feeling grateful for my friends.\n"
    };
    
    // Create write threads
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, write_entry, (void*)entries[i]);
        sleep(1); // Just to create a delay before reading
    }
    
    // Create read threads
    for (int i = 3; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, read_diary, NULL);
    }
    
    // Wait for all threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    pthread_mutex_destroy(&diary_mutex);
    
    return 0;
}