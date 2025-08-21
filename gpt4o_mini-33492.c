//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    char entries[MAX_ENTRIES][ENTRY_LENGTH];
    int count;
    pthread_mutex_t lock;
} Diary;

Diary diary;

void *add_entry(void *arg) {
    char *entry = (char *)arg;
    
    pthread_mutex_lock(&diary.lock);
    if (diary.count < MAX_ENTRIES) {
        strncpy(diary.entries[diary.count], entry, ENTRY_LENGTH);
        diary.count++;
        printf("Diary entry added: %s\n", entry);
    } else {
        printf("Diary is full. Cannot add entry: %s\n", entry);
    }
    pthread_mutex_unlock(&diary.lock);
    return NULL;
}

void *read_entries(void *arg) {
    pthread_mutex_lock(&diary.lock);
    printf("Current diary entries:\n");
    for (int i = 0; i < diary.count; i++) {
        printf("%d: %s\n", i + 1, diary.entries[i]);
    }
    pthread_mutex_unlock(&diary.lock);
    return NULL;
}

int main() {
    pthread_t threads[10];
    diary.count = 0;
    pthread_mutex_init(&diary.lock, NULL);

    char *sample_entries[] = {
        "Today I learned about multi-threading.",
        "Went for a long walk in the park.",
        "Started reading a new book.",
        "Had an amazing dinner with friends.",
        "Feeling grateful for the little things."
    };
    
    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, add_entry, (void *)sample_entries[i]);
        sleep(1); // Let the add_entry thread work
        pthread_create(&threads[i + 5], NULL, read_entries, NULL);
        sleep(1); // Allow reading after some entries
    }

    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&diary.lock);
    return 0;
}