//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of drones
#define MAX_DRONES 10

// Define the drone structure
typedef struct {
    char name[20];
    int x;
    int y;
    int z;
    int speed;
    int direction;
} drone_t;

// Define the function prototypes
void init_drones(drone_t drones[]);
void move_drone(drone_t *drone);
void turn_drone(drone_t *drone);
void display_drone(drone_t drone);

int main() {
    // Initialize the drones
    drone_t drones[MAX_DRONES];
    init_drones(drones);

    // Main loop
    while (1) {
        // Display the drones
        printf("\n");
        for (int i = 0; i < MAX_DRONES; i++) {
            display_drone(drones[i]);
        }

        // Move the drones
        for (int i = 0; i < MAX_DRONES; i++) {
            move_drone(&drones[i]);
        }

        // Turn the drones
        for (int i = 0; i < MAX_DRONES; i++) {
            turn_drone(&drones[i]);
        }

        // Wait for 1 second
        sleep(1);
    }

    return 0;
}

void init_drones(drone_t drones[]) {
    for (int i = 0; i < MAX_DRONES; i++) {
        strcpy(drones[i].name, "Drone ");
        sprintf(drones[i].name + 6, "%d", i + 1);
        drones[i].x = rand() % 100;
        drones[i].y = rand() % 100;
        drones[i].z = rand() % 100;
        drones[i].speed = rand() % 10 + 1;
        drones[i].direction = rand() % 360;
    }
}

void move_drone(drone_t *drone) {
    int distance = drone->speed * cos(drone->direction * M_PI / 180.0);
    drone->x += distance;
    drone->y += distance;
    drone->z += distance;
}

void turn_drone(drone_t *drone) {
    drone->direction += rand() % 360 - 180;
}

void display_drone(drone_t drone) {
    printf("Name: %s\n", drone.name);
    printf("Position: (%d, %d, %d)\n", drone.x, drone.y, drone.z);
    printf("Speed: %d\n", drone.speed);
    printf("Direction: %d degrees\n", drone.direction);
    printf("\n");
}