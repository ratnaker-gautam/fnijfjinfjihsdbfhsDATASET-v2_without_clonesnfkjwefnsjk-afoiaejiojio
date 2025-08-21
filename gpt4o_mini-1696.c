//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SPEED 10

typedef struct {
    int speed;
    int direction; // 0: stopped, 1: forward, -1: backward
    pthread_mutex_t lock;
} Vehicle;

void *vehicle_control(void *arg) {
    Vehicle *vehicle = (Vehicle *)arg;
    char command[20];

    while (1) {
        printf("Enter command (forward, backward, left, right, stop, speed <0-10>, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        pthread_mutex_lock(&vehicle->lock);
        
        if (strncmp(command, "forward", 7) == 0) {
            vehicle->direction = 1;
            printf("Vehicle moving forward.\n");
        } else if (strncmp(command, "backward", 8) == 0) {
            vehicle->direction = -1;
            printf("Vehicle moving backward.\n");
        } else if (strncmp(command, "left", 4) == 0) {
            printf("Vehicle turning left.\n");
        } else if (strncmp(command, "right", 5) == 0) {
            printf("Vehicle turning right.\n");
        } else if (strncmp(command, "stop", 4) == 0) {
            vehicle->direction = 0;
            printf("Vehicle stopped.\n");
        } else if (strncmp(command, "speed", 5) == 0) {
            int speed;
            sscanf(command + 6, "%d", &speed);
            if (speed >= 0 && speed <= MAX_SPEED) {
                vehicle->speed = speed;
                printf("Vehicle speed set to %d.\n", vehicle->speed);
            } else {
                printf("Invalid speed. Please choose between 0 and %d.\n", MAX_SPEED);
            }
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting control mode.\n");
            pthread_mutex_unlock(&vehicle->lock);
            break;
        } else {
            printf("Unknown command.\n");
        }
        
        pthread_mutex_unlock(&vehicle->lock);
    }
    
    return NULL;
}

void *vehicle_status(void *arg) {
    Vehicle *vehicle = (Vehicle *)arg;

    while (1) {
        pthread_mutex_lock(&vehicle->lock);
        if (vehicle->direction != 0) {
            printf("Vehicle status: Speed: %d, Direction: %s\n", vehicle->speed, vehicle->direction == 1 ? "Forward" : "Backward");
        } else {
            printf("Vehicle status: Speed: %d, Direction: Stopped\n", vehicle->speed);
        }
        pthread_mutex_unlock(&vehicle->lock);

        sleep(1); // Status update interval
    }

    return NULL;
}

int main() {
    Vehicle vehicle;
    vehicle.speed = 0;
    vehicle.direction = 0;
    pthread_mutex_init(&vehicle.lock, NULL);

    pthread_t control_thread;
    pthread_t status_thread;

    pthread_create(&control_thread, NULL, vehicle_control, (void *)&vehicle);
    pthread_create(&status_thread, NULL, vehicle_status, (void *)&vehicle);

    pthread_join(control_thread, NULL);
    
    // Clean up threads
    pthread_cancel(status_thread);
    pthread_join(status_thread, NULL);
    pthread_mutex_destroy(&vehicle.lock);

    return 0;
}