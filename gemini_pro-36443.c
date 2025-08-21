//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_LIBRARIES 10

typedef struct Library {
    char *name;
    int num_books;
} Library;

Library libraries[NUM_LIBRARIES];

pthread_mutex_t mutex;

void *thread_func(void *arg) {
    int library_id = *(int *)arg;

    pthread_mutex_lock(&mutex);

    printf("Thread %d: Reading library %s with %d books\n", library_id, libraries[library_id].name, libraries[library_id].num_books);

    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_LIBRARIES];

    pthread_mutex_init(&mutex, NULL);

    // Initialize libraries
    for (int i = 0; i < NUM_LIBRARIES; i++) {
        libraries[i].name = malloc(32);
        sprintf(libraries[i].name, "Library %d", i);
        libraries[i].num_books = rand() % 100 + 1;
    }

    // Create threads
    for (int i = 0; i < NUM_LIBRARIES; i++) {
        pthread_create(&threads[i], NULL, thread_func, &i);
    }

    // Join threads
    for (int i = 0; i < NUM_LIBRARIES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}