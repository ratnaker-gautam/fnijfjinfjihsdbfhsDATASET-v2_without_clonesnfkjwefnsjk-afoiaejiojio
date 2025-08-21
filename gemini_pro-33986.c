//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// The number of disks in the tower
#define NUM_DISKS 10

// The number of threads
#define NUM_THREADS 3

// The towers
int poles[NUM_THREADS];

// The mutex lock for the towers
pthread_mutex_t lock;

// The condition variables for the threads
pthread_cond_t cond_vars[NUM_THREADS];

// A thread function to move a disk from one pole to another
void move_disk(int disk, int from_pole, int to_pole) {
    // Acquire the lock for the towers
    pthread_mutex_lock(&lock);

    // Wait until it's the thread's turn to move a disk
    while (poles[from_pole] != disk) {
        pthread_cond_wait(&cond_vars[from_pole], &lock);
    }

    // Move the disk from the from pole to the to pole
    poles[from_pole] = 0;
    poles[to_pole] = disk;

    // Signal the other threads that it's their turn to move a disk
    pthread_cond_signal(&cond_vars[to_pole]);

    // Release the lock for the towers
    pthread_mutex_unlock(&lock);
}

// A thread function to solve the Tower of Hanoi problem
void solve_tower_of_hanoi(int num_disks, int from_pole, int to_pole, int via_pole) {
    // If there's only one disk, just move it to the to pole
    if (num_disks == 1) {
        move_disk(1, from_pole, to_pole);
        return;
    }

    // Recursively solve the problem for the smaller disk
    solve_tower_of_hanoi(num_disks - 1, from_pole, via_pole, to_pole);

    // Move the largest disk to the to pole
    move_disk(num_disks, from_pole, to_pole);

    // Recursively solve the problem for the smaller disk
    solve_tower_of_hanoi(num_disks - 1, via_pole, to_pole, from_pole);
}

int main() {
    // Initialize the towers
    for (int i = 0; i < NUM_THREADS; i++) {
        poles[i] = 0;
    }

    // Initialize the mutex lock and condition variables
    pthread_mutex_init(&lock, NULL);
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_cond_init(&cond_vars[i], NULL);
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, (void *)solve_tower_of_hanoi, (void *)NUM_DISKS);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex lock and condition variables
    pthread_mutex_destroy(&lock);
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_cond_destroy(&cond_vars[i]);
    }

    return 0;
}