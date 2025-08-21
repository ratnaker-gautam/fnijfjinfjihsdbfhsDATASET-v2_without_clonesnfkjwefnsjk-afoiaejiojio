//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char text[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int entryCount = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void addEntry(const char* text) {
    pthread_mutex_lock(&lock);
    if (entryCount >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        pthread_mutex_unlock(&lock);
        return;
    }
    strncpy(entries[entryCount].text, text, MAX_ENTRY_LENGTH);
    entries[entryCount].timestamp = time(NULL);
    entryCount++;
    printf("Entry added.\n");
    pthread_mutex_unlock(&lock);
}

void printEntries() {
    pthread_mutex_lock(&lock);
    printf("Diary entries:\n");
    for (int i = 0; i < entryCount; i++) {
        printf("%s - %s\n", ctime(&entries[i].timestamp), entries[i].text);
    }
    pthread_mutex_unlock(&lock);
}

void* diaryThread(void* arg) {
    while (1) {
        sleep(1);
        addEntry("Another day has passed...\n");
    }
    return NULL;
}

int main() {
    pthread_t threadID;
    int threadReturn;

    printf("Welcome to the Digital Diary!\n");
    addEntry("This is the first entry in my diary.\n");
    printEntries();

    threadReturn = pthread_create(&threadID, NULL, diaryThread, NULL);
    if (threadReturn!= 0) {
        printf("Error creating thread.\n");
        return 1;
    }

    while (1) {
        sleep(1);
        addEntry("I am still here...\n");
    }

    return 0;
}