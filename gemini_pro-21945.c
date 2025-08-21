//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DRONES 10

typedef struct {
    int id;
    char *name;
    int altitude;
    int speed;
    int heading;
    bool armed;
} drone;

drone drones[MAX_DRONES];
int num_drones = 0;

void add_drone(drone *d) {
    drones[num_drones++] = *d;
}

void remove_drone(int id) {
    for (int i = 0; i < num_drones; i++) {
        if (drones[i].id == id) {
            memmove(&drones[i], &drones[i + 1], (num_drones - i - 1) * sizeof(drone));
            num_drones--;
            break;
        }
    }
}

void print_drones() {
    for (int i = 0; i < num_drones; i++) {
        printf("Drone %d: %s, altitude %d, speed %d, heading %d, armed %d\n",
               drones[i].id, drones[i].name, drones[i].altitude, drones[i].speed, drones[i].heading, drones[i].armed);
    }
}

void arm_drone(int id) {
    for (int i = 0; i < num_drones; i++) {
        if (drones[i].id == id) {
            drones[i].armed = true;
            break;
        }
    }
}

void disarm_drone(int id) {
    for (int i = 0; i < num_drones; i++) {
        if (drones[i].id == id) {
            drones[i].armed = false;
            break;
        }
    }
}

void set_altitude(int id, int altitude) {
    for (int i = 0; i < num_drones; i++) {
        if (drones[i].id == id) {
            drones[i].altitude = altitude;
            break;
        }
    }
}

void set_speed(int id, int speed) {
    for (int i = 0; i < num_drones; i++) {
        if (drones[i].id == id) {
            drones[i].speed = speed;
            break;
        }
    }
}

void set_heading(int id, int heading) {
    for (int i = 0; i < num_drones; i++) {
        if (drones[i].id == id) {
            drones[i].heading = heading;
            break;
        }
    }
}

int main() {
    drone d1 = { 1, "Drone 1", 100, 50, 90, false };
    drone d2 = { 2, "Drone 2", 200, 100, 180, true };
    drone d3 = { 3, "Drone 3", 300, 150, 270, true };

    add_drone(&d1);
    add_drone(&d2);
    add_drone(&d3);

    print_drones();

    arm_drone(2);
    disarm_drone(3);
    set_altitude(1, 200);
    set_speed(2, 120);
    set_heading(3, 360);

    printf("\n");
    print_drones();

    remove_drone(2);

    printf("\n");
    print_drones();

    return 0;
}