//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <math.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_DRONES 5
#define COMMAND_THRESHOLD 10

typedef struct {
    int id;
    double x;
    double y;
    char command[MAX_COMMAND_LENGTH];
    pthread_mutex_t lock;
} Drone;

Drone drones[MAX_DRONES];
int drone_count = 0;

void* drone_controller(void* arg) {
    Drone* drone = (Drone*) arg;

    while (1) {
        pthread_mutex_lock(&drone->lock);
        
        if (strlen(drone->command) > 0) {
            // Simulate command execution
            printf("Drone %d executing command: %s\n", drone->id, drone->command);
            sleep(1); // Simulate delay in execution
            // Reset command after execution
            memset(drone->command, 0, MAX_COMMAND_LENGTH);
        }

        pthread_mutex_unlock(&drone->lock);
        usleep(500000); // Sleep for 500 ms to avoid busy waiting
    }

    return NULL;
}

void initialize_drones() {
    for (int i = 0; i < MAX_DRONES; i++) {
        drones[i].id = i + 1;
        drones[i].x = 0.0;
        drones[i].y = 0.0;
        memset(drones[i].command, 0, MAX_COMMAND_LENGTH);
        pthread_mutex_init(&drones[i].lock, NULL);
    }
}

void send_command(int id, const char* command) {
    if (id < 1 || id > MAX_DRONES) {
        printf("Invalid drone ID: %d\n", id);
        return;
    }

    pthread_mutex_lock(&drones[id - 1].lock);
    strncpy(drones[id - 1].command, command, MAX_COMMAND_LENGTH - 1);
    pthread_mutex_unlock(&drones[id - 1].lock);
}

void* user_input(void* arg) {
    while (1) {
        int id;
        char command[MAX_COMMAND_LENGTH];
        printf("Enter drone ID and command (e.g., 1 takeoff): ");
        scanf("%d %s", &id, command);
        send_command(id, command);
    }

    return NULL;
}

void display_drone_info() {
    for (int i = 0; i < MAX_DRONES; i++) {
        pthread_mutex_lock(&drones[i].lock);
        printf("Drone %d | Position: (%.2f, %.2f) | Current command: %s\n",
               drones[i].id, drones[i].x, drones[i].y, drones[i].command);
        pthread_mutex_unlock(&drones[i].lock);
    }
}

int main() {
    pthread_t controller_threads[MAX_DRONES];
    pthread_t input_thread;

    initialize_drones();

    // Start drone controllers
    for (int i = 0; i < MAX_DRONES; i++) {
        pthread_create(&controller_threads[i], NULL, drone_controller, (void*) &drones[i]);
    }

    // Start user input thread
    pthread_create(&input_thread, NULL, user_input, NULL);

    while (1) {
        display_drone_info();
        sleep(2); // Display drone information every 2 seconds
    }

    // Join threads (although in this infinite loop, they won't be reached)
    for (int i = 0; i < MAX_DRONES; i++) {
        pthread_join(controller_threads[i], NULL);
    }
    pthread_join(input_thread, NULL);

    return 0;
}