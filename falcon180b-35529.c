//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_ENTRIES 100

typedef struct {
    pthread_t thread_id;
    time_t timestamp;
    char message[MAX_ENTRIES];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void *thread_func(void *arg) {
    int i = (int) arg;
    char message[MAX_ENTRIES];

    printf("Thread %d starting...\n", i);
    sleep(1);

    printf("Thread %d writing to diary...\n", i);
    printf("Enter your message: ");
    fgets(message, MAX_ENTRIES, stdin);

    entries[num_entries].thread_id = pthread_self();
    entries[num_entries].timestamp = time(NULL);
    strncpy(entries[num_entries].message, message, MAX_ENTRIES);

    num_entries++;

    printf("Thread %d exiting...\n", i);
    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Diary entries:\n");
    for (i = 0; i < num_entries; i++) {
        printf("Thread ID: %lu\n", entries[i].thread_id);
        printf("Timestamp: %s\n", ctime(&entries[i].timestamp));
        printf("Message: %s\n\n", entries[i].message);
    }

    return 0;
}