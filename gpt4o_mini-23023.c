//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5

// Structure to hold thread data
typedef struct {
    int thread_id;
    int *shared_answer;
    pthread_mutex_t *lock;
} thread_data_t;

// Riddle question and answers
const char *riddle = "What has keys but can't open locks?";
const char *answers[] = {
    "A piano", 
    "A map", 
    "A computer keyboard", 
    "A treasure chest", 
    "A diary"
};

// Function to perform the riddle solving logic
void *solve_riddle(void *arg) {
    thread_data_t *data = (thread_data_t*) arg;

    // Simulate thinking time
    sleep(rand() % 3);
    
    // Locking mechanism to ensure safe access to shared answer
    pthread_mutex_lock(data->lock);
    
    // Print thread's attempt to solve the riddle
    printf("Thread %d attempts to answer: %s\n", data->thread_id, answers[data->thread_id]);
    
    // Contributing to the shared answer (arbitrarily picking the thread's answer)
    *data->shared_answer = data->thread_id;
    
    pthread_mutex_unlock(data->lock);
    
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int shared_answer = -1;
    pthread_mutex_t lock;

    // Initialize the mutex lock
    pthread_mutex_init(&lock, NULL);

    // Seed random number generator
    srand(time(NULL));

    // Create threads for riddle solving
    for(int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].shared_answer = &shared_answer;
        thread_data[i].lock = &lock;

        if(pthread_create(&threads[i], NULL, solve_riddle, &thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Join all the threads
    for(int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Final answer (based on last thread's execution)
    printf("The final answer is answer from thread: %d, which is: '%s'\n", shared_answer, answers[shared_answer]);
    
    // Clean up and exit
    pthread_mutex_destroy(&lock);
    return 0;
}