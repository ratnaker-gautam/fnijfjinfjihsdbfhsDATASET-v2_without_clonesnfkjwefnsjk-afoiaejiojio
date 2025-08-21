//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the thread structure
struct thread_data {
    int id;
    char name[20];
    int age;
};

// Function to be executed by each thread
void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    printf("Thread %d started. Name: %s Age: %d\n", data->id, data->name, data->age);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i, rc;
    struct thread_data data[MAX_THREADS];

    // Initialize the thread data
    for (i = 0; i < MAX_THREADS; i++) {
        sprintf(data[i].name, "Thread %d", i + 1);
        data[i].age = i + 1;
    }

    // Create the threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *) &data[i]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join the threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: Unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}