//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>

#define BUFFER_SIZE 1024
#define COMMAND_LENGTH 50

volatile sig_atomic_t keep_running = 1;

void handle_sigint(int sig) {
    keep_running = 0;
}

void clear_buffer(char *buffer) {
    memset(buffer, 0, BUFFER_SIZE);
}

struct Drone {
    char name[30];
    float altitude;
    float speed;
    int is_active;
};

void initialize_drone(struct Drone *drone, const char *name) {
    strncpy(drone->name, name, sizeof(drone->name) - 1);
    drone->altitude = 0.0;
    drone->speed = 0.0;
    drone->is_active = 0;
}

void take_off(struct Drone *drone) {
    drone->altitude = 10.0;
    drone->is_active = 1;
    printf("%s is taking off to %.2f meters!\n", drone->name, drone->altitude);
}

void land(struct Drone *drone) {
    drone->altitude = 0.0;
    drone->is_active = 0;
    printf("%s is landing on the ground.\n", drone->name);
}

void increase_altitude(struct Drone *drone, float increment) {
    if (drone->is_active) {
        drone->altitude += increment;
        printf("%s is ascending to %.2f meters.\n", drone->name, drone->altitude);
    } else {
        printf("Drone is not active. Please take off first.\n");
    }
}

void decrease_altitude(struct Drone *drone, float decrement) {
    if (drone->is_active && (drone->altitude - decrement >= 0)) {
        drone->altitude -= decrement;
        printf("%s is descending to %.2f meters.\n", drone->name, drone->altitude);
    } else {
        printf("Invalid descent. Ensure the drone is active and altitude is above zero.\n");
    }
}

void set_speed(struct Drone *drone, float speed) {
    if (drone->is_active) {
        drone->speed = speed;
        printf("%s is now flying at a speed of %.2f m/s.\n", drone->name, drone->speed);
    } else {
        printf("Drone is not active. Please take off first.\n");
    }
}

void display_status(struct Drone *drone) {
    printf("\nDrone: %s\n", drone->name);
    printf("Status: %s\n", drone->is_active ? "In Flight" : "On Ground");
    printf("Altitude: %.2f meters\n", drone->altitude);
    printf("Speed: %.2f m/s\n\n", drone->speed);
}

void display_help() {
    printf("\nAvailable Commands:\n");
    printf("1. takeoff - Take off the drone\n");
    printf("2. land - Land the drone\n");
    printf("3. ascend <meters> - Increase altitude\n");
    printf("4. descend <meters> - Decrease altitude\n");
    printf("5. speed <value> - Set flight speed\n");
    printf("6. status - Display drone status\n");
    printf("7. help - Display this help menu\n");
    printf("8. exit - Exit the application\n\n");
}

int main() {
    struct Drone my_drone;
    char command[COMMAND_LENGTH];
    char *token;
    
    signal(SIGINT, handle_sigint);

    initialize_drone(&my_drone, "Phantom-X");

    printf("Welcome to the Drone Remote Control System!\n");
    display_help();

    while (keep_running) {
        printf("Enter a command: ");
        fgets(command, COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        token = strtok(command, " ");
        if (token != NULL) {
            if (strcmp(token, "takeoff") == 0) {
                take_off(&my_drone);
            } else if (strcmp(token, "land") == 0) {
                land(&my_drone);
            } else if (strcmp(token, "ascend") == 0) {
                token = strtok(NULL, " ");
                if (token) {
                    increase_altitude(&my_drone, atof(token));
                } else {
                    printf("Please specify the altitude to ascend.\n");
                }
            } else if (strcmp(token, "descend") == 0) {
                token = strtok(NULL, " ");
                if (token) {
                    decrease_altitude(&my_drone, atof(token));
                } else {
                    printf("Please specify the altitude to descend.\n");
                }
            } else if (strcmp(token, "speed") == 0) {
                token = strtok(NULL, " ");
                if (token) {
                    set_speed(&my_drone, atof(token));
                } else {
                    printf("Please specify the speed value.\n");
                }
            } else if (strcmp(token, "status") == 0) {
                display_status(&my_drone);
            } else if (strcmp(token, "help") == 0) {
                display_help();
            } else if (strcmp(token, "exit") == 0) {
                printf("Exiting the Drone Control Application.\n");
                break;
            } else {
                printf("Unknown command. Type 'help' for a list of commands.\n");
            }
        }
    }

    return 0;
}