//Falcon-180B DATASET v1.0 Category: Password management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define PASSWORD_LENGTH 8

typedef struct {
    char password[PASSWORD_LENGTH + 1];
    int thread_id;
} ThreadData;

void *generate_password(void *arg) {
    ThreadData *data = arg;
    int i;

    // Generate a random password
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        data->password[i] = 'a' + rand() % 26;
    }
    data->password[PASSWORD_LENGTH] = '\0';

    // Print the generated password and thread ID
    printf("Thread %d generated password: %s\n", data->thread_id, data->password);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];
    int i;

    // Initialize thread data
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i;
    }

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_password, &data[i]);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}