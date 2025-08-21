//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_COMMAND_LENGTH 100
#define COMMAND_HISTORY_SIZE 10

typedef struct {
    char command[COMMAND_HISTORY_SIZE][MAX_COMMAND_LENGTH];
    int count;
} CommandHistory;

typedef struct {
    float altitude;
    float latitude;
    float longitude;
} DroneState;

CommandHistory command_history;
DroneState drone_state;

void init_command_history() {
    command_history.count = 0;
}

void add_to_history(const char *command) {
    if (command_history.count < COMMAND_HISTORY_SIZE) {
        strcpy(command_history.command[command_history.count++], command);
    } else {
        // Shift commands up and add new command at the end
        for (int i = 1; i < COMMAND_HISTORY_SIZE; i++) {
            strcpy(command_history.command[i - 1], command_history.command[i]);
        }
        strcpy(command_history.command[COMMAND_HISTORY_SIZE - 1], command);
    }
}

void print_command_history() {
    printf("Command History:\n");
    for (int i = 0; i < command_history.count; i++) {
        printf("%d: %s\n", i + 1, command_history.command[i]);
    }
}

void* drone_status_thread(void* arg) {
    while (1) {
        printf("Drone Status: Altitude = %.2f m, Latitude = %.2f, Longitude = %.2f\n",
               drone_state.altitude, drone_state.latitude, drone_state.longitude);
        sleep(2);
    }
    return NULL;
}

void execute_command(const char *command) {
    if (strcmp(command, "takeoff") == 0) {
        drone_state.altitude += 10.0;
        printf("Drone taking off. New altitude: %.2f m\n", drone_state.altitude);
    } else if (strcmp(command, "land") == 0) {
        if (drone_state.altitude >= 10.0) {
            drone_state.altitude -= 10.0;
            printf("Drone landing. New altitude: %.2f m\n", drone_state.altitude);
        } else {
            printf("Drone is already on the ground.\n");
        }
    } else if (strcmp(command, "move up") == 0) {
        drone_state.altitude += 5.0;
        printf("Drone moving up. New altitude: %.2f m\n", drone_state.altitude);
    } else if (strcmp(command, "move down") == 0) {
        if (drone_state.altitude >= 5.0) {
            drone_state.altitude -= 5.0;
            printf("Drone moving down. New altitude: %.2f m\n", drone_state.altitude);
        } else {
            printf("Drone cannot move down further.\n");
        }
    } else if (strcmp(command, "move forward") == 0) {
        drone_state.latitude += 0.001;
        printf("Drone moving forward. New latitude: %.6f\n", drone_state.latitude);
    } else if (strcmp(command, "move backward") == 0) {
        drone_state.latitude -= 0.001;
        printf("Drone moving backward. New latitude: %.6f\n", drone_state.latitude);
    } else if (strcmp(command, "move right") == 0) {
        drone_state.longitude += 0.001;
        printf("Drone moving right. New longitude: %.6f\n", drone_state.longitude);
    } else if (strcmp(command, "move left") == 0) {
        drone_state.longitude -= 0.001;
        printf("Drone moving left. New longitude: %.6f\n", drone_state.longitude);
    } else if(strcmp(command, "history") == 0){
        print_command_history();
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    
    drone_state.altitude = 0.0;
    drone_state.latitude = 0.0;
    drone_state.longitude = 0.0;

    init_command_history();

    pthread_t status_thread;
    pthread_create(&status_thread, NULL, drone_status_thread, NULL);

    printf("Welcome to the Drone Remote Control System!\n");
    printf("Available commands: takeoff, land, move up, move down, move forward, move backward, move right, move left, history\n");
    
    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        add_to_history(command);
        execute_command(command);
    }

    pthread_cancel(status_thread);
    return 0;
}