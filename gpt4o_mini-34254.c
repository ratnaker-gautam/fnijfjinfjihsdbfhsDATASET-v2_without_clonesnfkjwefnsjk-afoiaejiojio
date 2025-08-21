//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4
#define STOP 0

volatile int command = STOP; // command received by the vehicle
pthread_mutex_t command_mutex;

void* control_vehicle(void* arg) {
    while (1) {
        pthread_mutex_lock(&command_mutex);
        switch (command) {
            case FORWARD:
                printf("Vehicle moving forward...\n");
                break;
            case BACKWARD:
                printf("Vehicle moving backward...\n");
                break;
            case LEFT:
                printf("Vehicle turning left...\n");
                break;
            case RIGHT:
                printf("Vehicle turning right...\n");
                break;
            case STOP:
                printf("Vehicle stopped.\n");
                break;
            default:
                printf("Unknown command.\n");
                break;
        }
        pthread_mutex_unlock(&command_mutex);
        sleep(1); // simulate vehicle operation time
    }
    return NULL;
}

void* user_input(void* arg) {
    char input[10];
    while (1) {
        printf("Enter command (forward, backward, left, right, stop, exit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // remove newline character

        pthread_mutex_lock(&command_mutex);
        if (strcmp(input, "forward") == 0) {
            command = FORWARD;
        } else if (strcmp(input, "backward") == 0) {
            command = BACKWARD;
        } else if (strcmp(input, "left") == 0) {
            command = LEFT;
        } else if (strcmp(input, "right") == 0) {
            command = RIGHT;
        } else if (strcmp(input, "stop") == 0) {
            command = STOP;
        } else if (strcmp(input, "exit") == 0) {
            command = STOP; // stop the vehicle before exit
            pthread_mutex_unlock(&command_mutex);
            return NULL; // exit the input thread
        } else {
            printf("Invalid command.\n");
        }
        pthread_mutex_unlock(&command_mutex);
    }
    return NULL;
}

int main() {
    pthread_t vehicle_thread, input_thread;

    pthread_mutex_init(&command_mutex, NULL);

    // Create threads for controlling the vehicle and taking user input
    pthread_create(&vehicle_thread, NULL, control_vehicle, NULL);
    pthread_create(&input_thread, NULL, user_input, NULL);

    // Wait for the input thread to finish
    pthread_join(input_thread, NULL);
    
    // Optionally you can join vehilce_thread but in this case, it will run infinitely unless user exits
    // pthread_cancel(vehicle_thread);
    // pthread_join(vehicle_thread, NULL);

    // Cleanup
    pthread_mutex_destroy(&command_mutex);
    printf("Exiting the vehicle simulation.\n");
    return 0;
}