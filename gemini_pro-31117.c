//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DRONES 10

typedef struct {
    int id;
    char name[20];
    int altitude;
    int speed;
    int battery;
    bool is_flying;
} drone;

typedef struct {
    int num_drones;
    drone drones[MAX_DRONES];
} drone_fleet;

drone_fleet fleet;

void create_drone(int id, char *name) {
    fleet.drones[fleet.num_drones].id = id;
    strcpy(fleet.drones[fleet.num_drones].name, name);
    fleet.drones[fleet.num_drones].altitude = 0;
    fleet.drones[fleet.num_drones].speed = 0;
    fleet.drones[fleet.num_drones].battery = 100;
    fleet.drones[fleet.num_drones].is_flying = false;
    fleet.num_drones++;
}

void print_drone_info(drone *d) {
    printf("Drone ID: %d\n", d->id);
    printf("Drone Name: %s\n", d->name);
    printf("Drone Altitude: %d\n", d->altitude);
    printf("Drone Speed: %d\n", d->speed);
    printf("Drone Battery: %d\n", d->battery);
    printf("Drone Flying: %s\n", d->is_flying ? "Yes" : "No");
    printf("\n");
}

void take_off(drone *d) {
    if (!d->is_flying) {
        d->is_flying = true;
        d->altitude = 10;
        d->speed = 5;
        printf("Drone %s has taken off.\n", d->name);
    } else {
        printf("Drone %s is already flying.\n", d->name);
    }
}

void land(drone *d) {
    if (d->is_flying) {
        d->is_flying = false;
        d->altitude = 0;
        d->speed = 0;
        printf("Drone %s has landed.\n", d->name);
    } else {
        printf("Drone %s is already landed.\n", d->name);
    }
}

void increase_altitude(drone *d) {
    if (d->is_flying && d->altitude < 100) {
        d->altitude += 10;
        printf("Drone %s has increased its altitude to %d.\n", d->name, d->altitude);
    } else {
        printf("Drone %s is not flying or is already at its maximum altitude.\n", d->name);
    }
}

void decrease_altitude(drone *d) {
    if (d->is_flying && d->altitude > 0) {
        d->altitude -= 10;
        printf("Drone %s has decreased its altitude to %d.\n", d->name, d->altitude);
    } else {
        printf("Drone %s is not flying or is already at its minimum altitude.\n", d->name);
    }
}

void increase_speed(drone *d) {
    if (d->is_flying && d->speed < 100) {
        d->speed += 10;
        printf("Drone %s has increased its speed to %d.\n", d->name, d->speed);
    } else {
        printf("Drone %s is not flying or is already at its maximum speed.\n", d->name);
    }
}

void decrease_speed(drone *d) {
    if (d->is_flying && d->speed > 0) {
        d->speed -= 10;
        printf("Drone %s has decreased its speed to %d.\n", d->name, d->speed);
    } else {
        printf("Drone %s is not flying or is already at its minimum speed.\n", d->name);
    }
}

void main() {
    // Create a drone fleet
    fleet.num_drones = 0;
    create_drone(1, "Mavic Air 2");
    create_drone(2, "DJI Mini 2");
    create_drone(3, "Autel EVO II Pro");

    // Print the drone fleet
    printf("Drone Fleet:\n");
    for (int i = 0; i < fleet.num_drones; i++) {
        print_drone_info(&fleet.drones[i]);
    }

    // Take off drone 1
    take_off(&fleet.drones[0]);

    // Increase the altitude of drone 1
    increase_altitude(&fleet.drones[0]);

    // Increase the speed of drone 1
    increase_speed(&fleet.drones[0]);

    // Decrease the altitude of drone 1
    decrease_altitude(&fleet.drones[0]);

    // Decrease the speed of drone 1
    decrease_speed(&fleet.drones[0]);

    // Land drone 1
    land(&fleet.drones[0]);

    // Print the updated drone fleet
    printf("Updated Drone Fleet:\n");
    for (int i = 0; i < fleet.num_drones; i++) {
        print_drone_info(&fleet.drones[i]);
    }
}