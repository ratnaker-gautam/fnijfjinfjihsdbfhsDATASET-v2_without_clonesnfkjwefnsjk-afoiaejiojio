//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: multi-threaded
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// True if the drone is in the air
bool flying = false;
// True if the drone is taking off
bool taking_off = false;
// True if the drone is landing
bool landing = false;
// True if the drone is in auto mode
bool auto_mode = false;

// Thread functions
void *control_thread(void *arg);
void *autonomy_thread(void *arg);

// Main function
int main(int argc, char *argv[]) {
    // Create control thread
    pthread_t control_thread_id;
    if (pthread_create(&control_thread_id, NULL, control_thread, NULL) != 0) {
        perror("pthread_create");
        return EXIT_FAILURE;
    }
    // Create autonomy thread
    pthread_t autonomy_thread_id;
    if (pthread_create(&autonomy_thread_id, NULL, autonomy_thread, NULL) != 0) {
        perror("pthread_create");
        return EXIT_FAILURE;
    }

    // Join threads
    if (pthread_join(control_thread_id, NULL) != 0) {
        perror("pthread_join");
        return EXIT_FAILURE;
    }
    if (pthread_join(autonomy_thread_id, NULL) != 0) {
        perror("pthread_join");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Control thread
void *control_thread(void *arg) {
    while (true) {
        // Check for user input
        char c = getchar();

        // Handle input
        switch (c) {
            case 'w':
                // Take off
                taking_off = true;
                break;
            case 's':
                // Land
                landing = true;
                break;
            case 'a':
                // Move left
                printf("Moving left\n");
                break;
            case 'd':
                // Move right
                printf("Moving right\n");
                break;
            case 'q':
                // Quit
                return NULL;
        }
    }

    return NULL;
}

// Autonomy thread
void *autonomy_thread(void *arg) {
    while (true) {
        // Check if the drone is taking off
        if (taking_off) {
            // Take off the drone
            flying = true;
            taking_off = false;
            printf("Taking off\n");
        }

        // Check if the drone is landing
        if (landing) {
            // Land the drone
            flying = false;
            landing = false;
            printf("Landing\n");
        }

        // Check if the drone is in auto mode
        if (auto_mode) {
            // Fly the drone autonomously
            printf("Flying autonomously\n");
        }

        // Sleep for 100ms
        usleep(100000);
    }

    return NULL;
}