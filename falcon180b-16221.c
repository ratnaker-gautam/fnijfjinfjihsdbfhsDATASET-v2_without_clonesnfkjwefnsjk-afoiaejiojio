//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <signal.h>

// Global variable to store the current state of the light
int light_state = 0;

// Function to toggle the light
void toggle_light() {
    light_state =!light_state;
    printf("Light state toggled to %d\n", light_state);
}

// Function to handle the SIGINT signal
void handle_sigint(int signum) {
    toggle_light();
}

// Main thread
void* main_thread(void* arg) {
    while (1) {
        sleep(1);
        printf("Light state: %d\n", light_state);
    }
    return NULL;
}

// Signal handling thread
void* signal_thread(void* arg) {
    signal(SIGINT, handle_sigint);
    while (1) {
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t main_thread_id, signal_thread_id;

    // Create the main thread
    pthread_create(&main_thread_id, NULL, main_thread, NULL);

    // Create the signal handling thread
    pthread_create(&signal_thread_id, NULL, signal_thread, NULL);

    // Join the threads
    pthread_join(main_thread_id, NULL);
    pthread_join(signal_thread_id, NULL);

    return 0;
}