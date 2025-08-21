//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>
#include <pthread.h>

#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define RESET   "\x1b[0m"

// Define the states of the traffic light
enum state {
    RED_STATE,
    GREEN_STATE,
    YELLOW_STATE
};

// Define the next state for each state
enum state next_state[] = {
    GREEN_STATE,
    YELLOW_STATE,
    RED_STATE
};

// Define the duration of each state (in seconds)
int duration[] = {
    10,
    5,
    5
};

// Define the colors of each state
char *color[] = {
    RED,
    GREEN,
    YELLOW
};

// Define the current state of the traffic light
enum state current_state = RED_STATE;

// Define the thread that will control the state of the traffic light
pthread_t thread;

// Define the mutex that will be used to protect the state of the traffic light
pthread_mutex_t mutex;

// Define the condition variable that will be used to signal a change in state
pthread_cond_t cond;

// Handle the SIGINT signal (Ctrl+C)
void sigint_handler(int signum) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Signal a change in state
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);
}

// Function to change the state of the traffic light
void *change_state(void *arg) {
    while (true) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for a change in state
        pthread_cond_wait(&cond, &mutex);

        // Change the state of the traffic light
        current_state = next_state[current_state];

        // Print the new state of the traffic light
        printf("%s%s\n", color[current_state], RESET);

        // Sleep for the duration of the new state
        sleep(duration[current_state]);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    // Register the SIGINT signal handler
    signal(SIGINT, sigint_handler);

    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create the thread that will control the state of the traffic light
    pthread_create(&thread, NULL, change_state, NULL);

    // Main loop
    while (true) {
        // Wait for a change in state
        pthread_mutex_lock(&mutex);
        pthread_cond_wait(&cond, &mutex);
        pthread_mutex_unlock(&mutex);

        // Print the new state of the traffic light
        printf("%s%s\n", color[current_state], RESET);
    }

    // Join the thread that controls the state of the traffic light
    pthread_join(thread, NULL);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}