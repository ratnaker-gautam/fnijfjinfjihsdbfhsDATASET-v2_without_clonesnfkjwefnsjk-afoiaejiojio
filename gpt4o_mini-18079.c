//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 100
#define DRONE_NAME "X-Drone-3000"
#define STARTING_ALTITUDE 100 // in meters

typedef enum {
    IDLE,
    IN_FLIGHT,
    LANDING,
    EMERGENCY
} DroneState;

typedef struct {
    char name[50];
    int altitude;
    DroneState state;
} Drone;

// Function prototypes
void initialize_drone(Drone* drone);
void display_status(const Drone* drone);
void command_drone(Drone* drone, const char* command);
void take_off(Drone* drone);
void land_drone(Drone* drone);
void emergency_land(Drone* drone);
void increase_altitude(Drone* drone, int meters);
void decrease_altitude(Drone* drone, int meters);
void reset_drone(Drone* drone);

// Signal handler for emergency landing
void emergency_signal_handler(int signal) {
    printf("\nEmergency signal received!\n");
}

int main() {
    signal(SIGINT, emergency_signal_handler); // Handle Ctrl+C for emergency
    Drone myDrone;
    initialize_drone(&myDrone);

    char command[MAX_COMMAND_LENGTH];

    while (true) {
        display_status(&myDrone);
        printf("Enter command for %s: ", DRONE_NAME);
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Shutting down the drone control system...\n");
            break;
        }

        command_drone(&myDrone, command);
    }

    return 0;
}

void initialize_drone(Drone* drone) {
    strcpy(drone->name, DRONE_NAME);
    drone->altitude = STARTING_ALTITUDE;
    drone->state = IDLE;
    printf("Initializing %s...\n", drone->name);
}

void display_status(const Drone* drone) {
    printf("\n--- Drone Status ---\n");
    printf("Drone Name: %s\n", drone->name);
    printf("Altitude: %d meters\n", drone->altitude);
    printf("State: ");
    switch (drone->state) {
        case IDLE: printf("Idle\n"); break;
        case IN_FLIGHT: printf("In Flight\n"); break;
        case LANDING: printf("Landing\n"); break;
        case EMERGENCY: printf("Emergency\n"); break;
    }
    printf("---------------------\n");
}

void command_drone(Drone* drone, const char* command) {
    if (strcmp(command, "take off") == 0) {
        take_off(drone);
    } else if (strcmp(command, "land") == 0) {
        land_drone(drone);
    } else if (strncmp(command, "rise ", 5) == 0) {
        int meters = atoi(command + 5);
        increase_altitude(drone, meters);
    } else if (strncmp(command, "drop ", 5) == 0) {
        int meters = atoi(command + 5);
        decrease_altitude(drone, meters);
    } else if (strcmp(command, "emergency") == 0) {
        emergency_land(drone);
    } else if (strcmp(command, "reset") == 0) {
        reset_drone(drone);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void take_off(Drone* drone) {
    if (drone->state == IDLE) {
        drone->state = IN_FLIGHT;
        printf("%s has taken off!\n", drone->name);
    } else {
        printf("Drone is already in flight!\n");
    }
}

void land_drone(Drone* drone) {
    if (drone->state == IN_FLIGHT) {
        drone->state = LANDING;
        printf("%s is landing...\n", drone->name);
        sleep(2); // Simulate landing time
        drone->altitude = 0;
        drone->state = IDLE;
        printf("%s has landed safely.\n", drone->name);
    } else {
        printf("Drone is not in flight!\n");
    }
}

void emergency_land(Drone* drone) {
    drone->state = EMERGENCY;
    printf("Emergency landing initiated for %s!\n", drone->name);
    sleep(1); // Simulate emergency landing
    drone->altitude = 0;
    drone->state = IDLE;
    printf("%s has landed due to emergency.\n", drone->name);
}

void increase_altitude(Drone* drone, int meters) {
    if (drone->state == IN_FLIGHT) {
        drone->altitude += meters;
        printf("%s ascended to %d meters.\n", drone->name, drone->altitude);
    } else {
        printf("Can't increase altitude, the drone isn't in flight!\n");
    }
}

void decrease_altitude(Drone* drone, int meters) {
    if (drone->state == IN_FLIGHT) {
        drone->altitude -= meters;
        if (drone->altitude < 0) {
            drone->altitude = 0; // Prevent going below ground level
        }
        printf("%s descended to %d meters.\n", drone->name, drone->altitude);
    } else {
        printf("Can't decrease altitude, the drone isn't in flight!\n");
    }
}

void reset_drone(Drone* drone) {
    printf("Resetting %s...\n", drone->name);
    drone->altitude = STARTING_ALTITUDE;
    drone->state = IDLE;
    printf("%s has been reset to starting altitude of %d meters.\n", drone->name, drone->altitude);
}