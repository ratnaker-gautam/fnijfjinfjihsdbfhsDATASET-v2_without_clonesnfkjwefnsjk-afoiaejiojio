//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_DRONE_COUNT 5

typedef struct {
    int drone_id;
    float altitude;
    float latitude;
    float longitude;
    int is_flying;
} Drone;

typedef struct {
    Drone drones[MAX_DRONE_COUNT];
    int drone_count;
} DroneFleet;

void init_drone(Drone *drone, int id) {
    drone->drone_id = id;
    drone->altitude = 0.0;
    drone->latitude = 0.0;
    drone->longitude = 0.0;
    drone->is_flying = 0;
}

void init_fleet(DroneFleet *fleet) {
    fleet->drone_count = MAX_DRONE_COUNT;
    for (int i = 0; i < MAX_DRONE_COUNT; i++) {
        init_drone(&fleet->drones[i], i + 1);
    }
}

void take_off(Drone *drone) {
    if (!drone->is_flying) {
        drone->altitude = 10.0; // Take off to 10 meters
        drone->is_flying = 1;
        printf("Drone %d took off to %.2f meters.\n", drone->drone_id, drone->altitude);
    } else {
        printf("Drone %d is already flying at %.2f meters.\n", drone->drone_id, drone->altitude);
    }
}

void land(Drone *drone) {
    if (drone->is_flying) {
        drone->altitude = 0.0;
        drone->is_flying = 0;
        printf("Drone %d landed safely.\n", drone->drone_id);
    } else {
        printf("Drone %d is already on the ground.\n", drone->drone_id);
    }
}

void move_to(Drone *drone, float latitude, float longitude) {
    if (drone->is_flying) {
        drone->latitude = latitude;
        drone->longitude = longitude;
        printf("Drone %d moved to Latitude: %.6f, Longitude: %.6f.\n", drone->drone_id, drone->latitude, drone->longitude);
    } else {
        printf("Drone %d is not in the air. Please take off first.\n", drone->drone_id);
    }
}

void display_status(Drone *drone) {
    printf("Drone %d Status:\n", drone->drone_id);
    printf("Altitude: %.2f meters\n", drone->altitude);
    printf("Position: Latitude: %.6f, Longitude: %.6f\n", drone->latitude, drone->longitude);
    printf("Flying Status: %s\n", drone->is_flying ? "In the air" : "On the ground");
}

void command_fleet(DroneFleet *fleet) {
    char command[MAX_COMMAND_LENGTH];
    int drone_id;
    float latitude, longitude;

    while (1) {
        printf("\nEnter command (takeoff, land, move, status, exit): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Trim newline

        if (strcmp(command, "exit") == 0) {
            printf("Exiting control program.\n");
            break;
        } else if (strcmp(command, "status") == 0) {
            printf("Enter drone ID (1-%d): ", MAX_DRONE_COUNT);
            scanf("%d", &drone_id);
            while(getchar() != '\n'); // Clear input buffer
            if (drone_id >= 1 && drone_id <= MAX_DRONE_COUNT) {
                display_status(&fleet->drones[drone_id - 1]);
            } else {
                printf("Invalid drone ID.\n");
            }
        } else if (strcmp(command, "takeoff") == 0) {
            printf("Enter drone ID (1-%d): ", MAX_DRONE_COUNT);
            scanf("%d", &drone_id);
            while(getchar() != '\n'); // Clear input buffer
            if (drone_id >= 1 && drone_id <= MAX_DRONE_COUNT) {
                take_off(&fleet->drones[drone_id - 1]);
            } else {
                printf("Invalid drone ID.\n");
            }
        } else if (strcmp(command, "land") == 0) {
            printf("Enter drone ID (1-%d): ", MAX_DRONE_COUNT);
            scanf("%d", &drone_id);
            while(getchar() != '\n'); // Clear input buffer
            if (drone_id >= 1 && drone_id <= MAX_DRONE_COUNT) {
                land(&fleet->drones[drone_id - 1]);
            } else {
                printf("Invalid drone ID.\n");
            }
        } else if (strcmp(command, "move") == 0) {
            printf("Enter drone ID (1-%d): ", MAX_DRONE_COUNT);
            scanf("%d", &drone_id);
            printf("Enter new Latitude: ");
            scanf("%f", &latitude);
            printf("Enter new Longitude: ");
            scanf("%f", &longitude);
            while(getchar() != '\n'); // Clear input buffer
            if (drone_id >= 1 && drone_id <= MAX_DRONE_COUNT) {
                move_to(&fleet->drones[drone_id - 1], latitude, longitude);
            } else {
                printf("Invalid drone ID.\n");
            }
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

int main() {
    DroneFleet fleet;
    init_fleet(&fleet);
    command_fleet(&fleet);

    return 0;
}