//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_SPEED 100
#define MAX_HEIGHT 500
#define MAX_DISTANCE 1000

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} coordinate;

typedef struct {
    coordinate position;
    int16_t speed;
    int16_t height;
    int16_t distance;
} drone;

void init_drone(drone *d, int16_t x, int16_t y, int16_t z, int16_t speed, int16_t height, int16_t distance) {
    d->position.x = x;
    d->position.y = y;
    d->position.z = z;
    d->speed = speed;
    d->height = height;
    d->distance = distance;
}

void print_drone(drone *d) {
    printf("Drone: (%d, %d, %d)", d->position.x, d->position.y, d->position.z);
    printf("Speed: %d", d->speed);
    printf("Height: %d", d->height);
    printf("Distance: %d\n", d->distance);
}

int main() {
    drone d;

    // Initialize the drone
    init_drone(&d, 0, 0, 0, 0, 0, 0);

    // Print the drone's initial state
    print_drone(&d);

    // Set the drone's speed
    d.speed = MAX_SPEED;

    // Set the drone's height
    d.height = MAX_HEIGHT;

    // Set the drone's distance
    d.distance = MAX_DISTANCE;

    // Print the drone's final state
    print_drone(&d);

    return 0;
}