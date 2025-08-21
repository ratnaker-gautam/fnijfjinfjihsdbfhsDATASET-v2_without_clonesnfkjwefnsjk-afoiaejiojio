//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3

// Define the vehicle's movements
#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

// Define the vehicle's position
typedef struct {
    int x;
    int y;
} Vehicle;

// Initialize the vehicle's position
void init_vehicle() {
    Vehicle v;
    v.x = 0;
    v.y = 0;
    return v;
}

// Move the vehicle in a given direction
void move_vehicle(Vehicle *v, int direction) {
    switch (direction) {
        case UP:
            v->y -= SPEED;
            break;
        case DOWN:
            v->y += SPEED;
            break;
        case LEFT:
            v->x -= SPEED;
            break;
        case RIGHT:
            v->x += SPEED;
            break;
        default:
            break;
    }
}

// Print the vehicle's position
void print_vehicle(Vehicle v) {
    int i, j;
    for (i = 0; i < v.y; i++) {
        for (j = 0; j < v.x; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

// Generate a random number within a given range
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Generate a random vehicle's position within the screen's boundaries
Vehicle rand_vehicle() {
    Vehicle v;
    v.x = rand_range(0, WIDTH - 1);
    v.y = rand_range(0, HEIGHT - 1);
    return v;
}

// Generate a random vehicle's movement
int rand_movement() {
    int m;
    m = rand() % 4;
    return m;
}

// Simulate the vehicle's movements
void simulate_vehicle(Vehicle v) {
    int m, i;
    for (i = 0; i < 10; i++) {
        m = rand_movement();
        move_vehicle(&v, m);
        print_vehicle(v);
        usleep(100000);
    }
}

// Main function
int main() {
    srand(time(NULL));
    Vehicle v;
    v = rand_vehicle();
    simulate_vehicle(v);
    return 0;
}