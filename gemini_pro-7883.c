//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Define the thread function
void *thread_function(void *arg) {
    // Cast the argument to an integer
    int *num = (int *)arg;

    // Print the integer passed to the thread
    printf("Thread %d: %d\n", pthread_self(), *num);

    // Sleep for 1 second
    sleep(1);

    // Return the integer passed to the thread
    return arg;
}

// Create a thread function
pthread_t create_thread(void *(*thread_function)(void *), void *arg) {
    // Declare the thread
    pthread_t thread;

    // Create the thread
    pthread_create(&thread, NULL, thread_function, arg);

    // Return the thread
    return thread;
}

// Join a thread function
void join_thread(pthread_t thread) {
    // Join the thread
    pthread_join(thread, NULL);
}

// Main function
int main() {
    // Create an array of integers
    int nums[] = {1, 2, 3, 4, 5};

    // Create an array of threads
    pthread_t threads[5];

    // Create the threads
    for (int i = 0; i < 5; i++) {
        threads[i] = create_thread(thread_function, &nums[i]);
    }

    // Join the threads
    for (int i = 0; i < 5; i++) {
        join_thread(threads[i]);
    }

    // Exit the program
    return 0;
}