//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define ARRAY_SIZE 100000

// Global array to be processed
int global_array[ARRAY_SIZE];

// Mutex for synchronization
pthread_mutex_t mutex;

// Node structure for the linked list
struct node {
    int data;
    struct node *next;
};

// Function to generate random numbers and fill the global array
void *generate_random_numbers(void *arg) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        global_array[i] = rand() % 1000; // Fill with random numbers 0-999
    }
    return NULL;
}

// Function to compute the sum of elements in a section of the array
void *compute_sum(void *arg) {
    int thread_id = *((int *)arg);
    int portion_size = ARRAY_SIZE / NUM_THREADS;
    int start_index = thread_id * portion_size;
    int end_index = (thread_id + 1) * portion_size;

    // Ensure last thread gets any remaining numbers
    if (thread_id == NUM_THREADS - 1) {
        end_index = ARRAY_SIZE;
    }

    long long sum = 0;
    for (int i = start_index; i < end_index; i++) {
        sum += global_array[i];
    }

    // Lock the mutex to safely update the linked list
    pthread_mutex_lock(&mutex);
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data = sum;
    new_node->next = NULL;
    // For simplicity, we’ll just print the sum directly
    printf("Sum calculated by thread %d: %lld\n", thread_id, sum);
    pthread_mutex_unlock(&mutex); // Unlock the mutex

    return NULL;
}

// Function to initialize the linked list and its head
void initialize_linked_list(struct node **head) {
    *head = NULL; // Start with an empty list
}

// Main function to demonstrate the multithreaded performance-critical component
int main() {
    srand(time(NULL)); // Seed random number generator
    pthread_mutex_init(&mutex, NULL); // Initialize the mutex

    // Create a thread array
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize and launch the random number generator thread
    pthread_t generator_thread;
    pthread_create(&generator_thread, NULL, generate_random_numbers, NULL);
    pthread_join(generator_thread, NULL); // Wait for it to finish

    // Launch sum computation threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i; // Assign thread ids
        pthread_create(&threads[i], NULL, compute_sum, (void *)&thread_ids[i]);
    }

    // Join threads to ensure completion
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&mutex);

    return 0;
}