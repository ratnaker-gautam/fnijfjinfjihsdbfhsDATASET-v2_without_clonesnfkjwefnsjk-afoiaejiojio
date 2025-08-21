//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

#define MAX_DRONES 5
#define COMMAND_LENGTH 50

typedef struct {
    int id;
    char command[COMMAND_LENGTH];
    pthread_mutex_t lock;
} Drone;

Drone drones[MAX_DRONES];

void* drone_function(void* arg) {
    Drone* drone = (Drone*)arg;
    while (1) {
        // Simulating drone's autonomous behavior
        pthread_mutex_lock(&drone->lock);
        if (strlen(drone->command) > 0) {
            printf("Drone %d executing command: %s\n", drone->id, drone->command);
            // Simulate command execution delay
            sleep(1);
            // Clear the command after execution
            memset(drone->command, 0, COMMAND_LENGTH);
        }
        pthread_mutex_unlock(&drone->lock);
        sleep(1); // wait before checking again
    }
    return NULL;
}

void initialize_drones() {
    for (int i = 0; i < MAX_DRONES; i++) {
        drones[i].id = i;
        memset(drones[i].command, 0, COMMAND_LENGTH);
        pthread_mutex_init(&drones[i].lock, NULL);
        pthread_t thread;
        pthread_create(&thread, NULL, drone_function, &drones[i]);
        pthread_detach(thread); // allow threads to run independently
    }
}

void handle_command(int drone_id, const char* command) {
    if (drone_id < 0 || drone_id >= MAX_DRONES) {
        printf("Invalid drone ID!\n");
        return;
    }
    pthread_mutex_lock(&drones[drone_id].lock);
    strncpy(drones[drone_id].command, command, COMMAND_LENGTH - 1);
    drones[drone_id].command[COMMAND_LENGTH - 1] = '\0'; // ensure null-termination
    pthread_mutex_unlock(&drones[drone_id].lock);
}

void signal_handler(int sig) {
    printf("Exiting...\n");
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler);

    initialize_drones();

    char input[COMMAND_LENGTH + 10];
    printf("Enter commands in the format 'drone_id command'. Type 'exit' to quit.\n");
    while (1) {
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);
        
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }

        int drone_id;
        char command[COMMAND_LENGTH];
        if (sscanf(input, "%d %49[^\n]", &drone_id, command) == 2) {
            handle_command(drone_id, command);
        } else {
            printf("Invalid input format. Please use 'drone_id command'.\n");
        }
    }

    return 0;
}