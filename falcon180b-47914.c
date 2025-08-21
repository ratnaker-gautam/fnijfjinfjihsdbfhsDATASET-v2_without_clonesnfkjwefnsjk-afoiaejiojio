//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define PASSWORD_LENGTH 12

struct thread_data {
    int thread_id;
    char password[PASSWORD_LENGTH];
};

void *generate_password(void *data) {
    struct thread_data *thread_data = (struct thread_data *) data;
    int thread_id = thread_data->thread_id;
    char password[PASSWORD_LENGTH];

    // Generate a random password
    srand(time(NULL) + thread_id);
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = rand() % 94 + 33; // Use printable ASCII characters
    }
    password[PASSWORD_LENGTH - 1] = '\0';

    // Copy the password to the thread's data structure
    strcpy(thread_data->password, password);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_password, &thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print generated passwords
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d generated password: %s\n", i, thread_data[i].password);
    }

    return 0;
}