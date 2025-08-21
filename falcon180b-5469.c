//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3

// Define the vehicle structure
typedef struct {
    int x, y; // Position
    int dx, dy; // Velocity
} Vehicle;

// Initialize the vehicle
void init_vehicle(Vehicle *v) {
    v->x = 0;
    v->y = 0;
    v->dx = 0;
    v->dy = 0;
}

// Move the vehicle
void move_vehicle(Vehicle *v) {
    v->x += v->dx;
    v->y += v->dy;

    // Check for collision with walls
    if (v->x < 0 || v->x >= WIDTH || v->y < 0 || v->y >= HEIGHT) {
        v->dx = -v->dx;
        v->dy = -v->dy;
    }
}

// Draw the vehicle
void draw_vehicle(Vehicle v) {
    int x = v.x;
    int y = v.y;

    printf("\033[H\033[2J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x) {
                printf("\033[31m*\033[0m"); // Red color for vehicle
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator

    Vehicle v;
    init_vehicle(&v);

    int key;
    while (1) {
        draw_vehicle(v);

        key = getchar();
        if (key == 'w' || key == 'W') {
            v.dy = SPEED;
            v.dx = 0;
        } else if (key =='s' || key == 'S') {
            v.dy = -SPEED;
            v.dx = 0;
        } else if (key == 'a' || key == 'A') {
            v.dx = -SPEED;
            v.dy = 0;
        } else if (key == 'd' || key == 'D') {
            v.dx = SPEED;
            v.dy = 0;
        }

        move_vehicle(&v);
    }

    return 0;
}