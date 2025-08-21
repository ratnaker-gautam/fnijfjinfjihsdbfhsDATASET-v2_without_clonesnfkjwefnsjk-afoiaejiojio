//Falcon-180B DATASET v1.0 Category: Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define STACK_SIZE 4096

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Flag to indicate if game is over
int game_over = 0;

// Function to be executed by each thread
void* thread_func(void* arg) {
    // Get thread ID
    int tid = *(int*) arg;

    // Lock mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Wait for turn to play
    printf("Thread %d is waiting...\n", tid);
    pthread_cond_wait(&cond, &mutex);
    printf("Thread %d got the turn.\n", tid);

    // Play the game
    int score = rand() % 100;
    printf("Thread %d scored %d points.\n", tid, score);

    // Update global score
    int global_score = 0;
    pthread_mutex_lock(&mutex);
    global_score += score;
    printf("Global score: %d\n", global_score);
    pthread_mutex_unlock(&mutex);

    // Check if game is over
    if (global_score >= 1000) {
        game_over = 1;
    }

    // Unlock mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    // Notify other threads that this thread is done
    pthread_cond_signal(&cond);

    return NULL;
}

int main() {
    // Create threads
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}