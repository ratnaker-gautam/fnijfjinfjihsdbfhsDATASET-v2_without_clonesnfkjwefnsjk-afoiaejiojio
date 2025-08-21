//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_THREADS 5
#define MAX_ITEMS 10

// Structure to hold data for each thread
typedef struct {
    int thread_id;
    int item_count;
    char message[50];
} thread_data;

// Shared resource
int shared_data[MAX_ITEMS];
int item_index = 0;
pthread_mutex_t mutex;

// Function for the threads to produce data
void *produce(void *arg) {
    thread_data *data = (thread_data *)arg;
    
    for (int i = 0; i < data->item_count; i++) {
        int item = rand() % 100;
        
        pthread_mutex_lock(&mutex);
        
        if (item_index < MAX_ITEMS) {
            shared_data[item_index] = item;
            printf("Producer %d produced item %d\n", data->thread_id, item);
            item_index++;
        } else {
            printf("Producer %d: Shared array is full, cannot produce more items.\n", data->thread_id);
        }
        
        pthread_mutex_unlock(&mutex);
        sleep(rand() % 3); // Sleep for random time to simulate work
    }

    pthread_exit(NULL);
}

// Function for the threads to consume data
void *consume(void *arg) {
    thread_data *data = (thread_data *)arg;
    
    for (int i = 0; i < data->item_count; i++) {
        pthread_mutex_lock(&mutex);
        
        if (item_index > 0) {
            int item = shared_data[item_index - 1];
            item_index--;
            printf("Consumer %d consumed item %d\n", data->thread_id, item);
        } else {
            printf("Consumer %d: No items to consume.\n", data->thread_id);
        }
        
        pthread_mutex_unlock(&mutex);
        sleep(rand() % 3); // Sleep for random time to simulate work
    }
    
    pthread_exit(NULL);
}

int main() {
    pthread_t producers[MAX_THREADS], consumers[MAX_THREADS];
    thread_data producer_data[MAX_THREADS], consumer_data[MAX_THREADS];
    
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);
    
    // Seed random number generator
    srand(time(NULL));
    
    // Create producer threads
    for (int i = 0; i < MAX_THREADS; i++) {
        producer_data[i].thread_id = i + 1;
        producer_data[i].item_count = rand() % 5 + 1; // Each producer will produce between 1 to 5 items
        pthread_create(&producers[i], NULL, produce, (void *)&producer_data[i]);
    }
    
    // Create consumer threads
    for (int i = 0; i < MAX_THREADS; i++) {
        consumer_data[i].thread_id = i + 1;
        consumer_data[i].item_count = rand() % 5 + 1; // Each consumer will consume between 1 to 5 items
        pthread_create(&consumers[i], NULL, consume, (void *)&consumer_data[i]);
    }
    
    // Wait for all producer threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(producers[i], NULL);
    }
    
    // Wait for all consumer threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(consumers[i], NULL);
    }
    
    // Destroy mutex
    pthread_mutex_destroy(&mutex);
    
    printf("All producers and consumers have finished their tasks.\n");
    
    return 0;
}