//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_THREADS 5
#define MAX_CLIENTS 20

typedef struct {
    int client_id;
    int processing_time;
} client_t;

pthread_mutex_t print_mutex;

void* handle_client(void* arg) {
    client_t* client = (client_t*)arg;
    
    // Simulate processing time
    sleep(client->processing_time);
    
    // Lock the output to print client response
    pthread_mutex_lock(&print_mutex);
    printf("Client %d processed in %d seconds.\n", client->client_id, client->processing_time);
    pthread_mutex_unlock(&print_mutex);
    
    free(client);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_count = 0;
    srand(time(NULL));  // Seed the random number generator

    // Initializing mutex
    if (pthread_mutex_init(&print_mutex, NULL) != 0) {
        fprintf(stderr, "Mutex initialization failed\n");
        return EXIT_FAILURE;
    }

    while (thread_count < MAX_CLIENTS) {
        // Create a new client with a unique ID and random processing time
        client_t* new_client = malloc(sizeof(client_t));
        if (new_client == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            break;
        }
        new_client->client_id = thread_count + 1;
        new_client->processing_time = rand() % 5 + 1; // Random time between 1 and 5 seconds

        // Start a new thread
        if (pthread_create(&threads[thread_count % MAX_THREADS], NULL, handle_client, new_client) != 0) {
            fprintf(stderr, "Thread creation failed\n");
            free(new_client);
            continue;
        }

        // Increment thread_count and join threads every MAX_THREADS
        thread_count++;
        if (thread_count % MAX_THREADS == 0) {
            for (int i = 0; i < MAX_THREADS; i++) {
                pthread_join(threads[i], NULL); // Wait for threads to finish
            }
        }
    }

    // Join remaining threads
    for (int i = 0; i < thread_count % MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up mutex
    pthread_mutex_destroy(&print_mutex);

    printf("All clients processed.\n");
    return EXIT_SUCCESS;
}