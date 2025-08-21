//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LEN 50

// Drone struct to hold state
typedef struct {
    int altitude;
    int speed;
    int isFlying;
    pthread_mutex_t lock;
} Drone;

// Function prototypes
void* drone_control_thread(void* arg);
void take_off(Drone* drone);
void land(Drone* drone);
void adjust_speed(Drone* drone, int speed);
void show_status(Drone* drone);

int main() {
    Drone my_drone = {0, 0, 0, PTHREAD_MUTEX_INITIALIZER};
    pthread_t tid;

    // Create a thread to control the drone
    if (pthread_create(&tid, NULL, drone_control_thread, (void*)&my_drone) != 0) {
        fprintf(stderr, "Error creating the drone control thread\n");
        return 1;
    }

    // Main input loop
    char command[MAX_COMMAND_LEN];
    while (1) {
        printf("Enter command (takeoff, land, speed <value>, status, exit): ");
        fgets(command, MAX_COMMAND_LEN, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "takeoff") == 0) {
            take_off(&my_drone);
        } else if (strcmp(command, "land") == 0) {
            land(&my_drone);
        } else if (strncmp(command, "speed", 5) == 0) {
            int speed = atoi(&command[6]);
            adjust_speed(&my_drone, speed);
        } else if (strcmp(command, "status") == 0) {
            show_status(&my_drone);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    // Cleanup and exit
    pthread_cancel(tid);
    pthread_join(tid, NULL);
    pthread_mutex_destroy(&my_drone.lock);
    printf("Drone control program terminated.\n");
    return 0;
}

void* drone_control_thread(void* arg) {
    Drone* drone = (Drone*)arg;
    while (1) {
        pthread_mutex_lock(&drone->lock);
        if (drone->isFlying) {
            printf("Drone is flying at altitude %d feet and speed %d mph.\n", 
                drone->altitude, drone->speed);
        }
        pthread_mutex_unlock(&drone->lock);
        sleep(2); // simulate drone status check interval
    }
}

void take_off(Drone* drone) {
    pthread_mutex_lock(&drone->lock);
    if (!drone->isFlying) {
        drone->isFlying = 1;
        drone->altitude = 100; // Take off altitude
        printf("Drone taking off...\n");
    } else {
        printf("Drone is already airborne.\n");
    }
    pthread_mutex_unlock(&drone->lock);
}

void land(Drone* drone) {
    pthread_mutex_lock(&drone->lock);
    if (drone->isFlying) {
        drone->isFlying = 0;
        drone->altitude = 0; // Reset to ground level
        printf("Drone landing...\n");
    } else {
        printf("Drone is already on the ground.\n");
    }
    pthread_mutex_unlock(&drone->lock);
}

void adjust_speed(Drone* drone, int speed) {
    pthread_mutex_lock(&drone->lock);
    if (drone->isFlying) {
        drone->speed = speed;
        printf("Drone speed adjusted to %d mph.\n", speed);
    } else {
        printf("Cannot adjust speed. The drone is not flying.\n");
    }
    pthread_mutex_unlock(&drone->lock);
}

void show_status(Drone* drone) {
    pthread_mutex_lock(&drone->lock);
    if (drone->isFlying) {
        printf("Drone is currently flying at an altitude of %d feet and speed of %d mph.\n",
            drone->altitude, drone->speed);
    } else {
        printf("Drone is not flying. Altitude is at ground level.\n");
    }
    pthread_mutex_unlock(&drone->lock);
}