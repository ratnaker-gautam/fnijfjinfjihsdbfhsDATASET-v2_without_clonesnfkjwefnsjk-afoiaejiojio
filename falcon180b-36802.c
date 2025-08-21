//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3
#define DELAY 100000

// Define the vehicle
typedef struct {
    int x, y;
    int dx, dy;
} Vehicle;

// Initialize the vehicle
void init_vehicle(Vehicle* v) {
    v->x = 0;
    v->y = HEIGHT / 2;
    v->dx = SPEED;
    v->dy = 0;
}

// Move the vehicle
void move_vehicle(Vehicle* v) {
    v->x += v->dx;
    v->y += v->dy;

    // Wrap around the screen
    if (v->x < 0) {
        v->x = WIDTH - 1;
    } else if (v->x >= WIDTH) {
        v->x = 0;
    }

    if (v->y < 0) {
        v->y = HEIGHT - 1;
    } else if (v->y >= HEIGHT) {
        v->y = 0;
    }
}

// Draw the vehicle
void draw_vehicle(Vehicle v) {
    printf("\033[H\033[2J"); // Clear the screen
    printf("\033[?25l"); // Hide the cursor

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == v.y && j == v.x) {
                printf("\033[1;31m*\033[0m"); // Red asterisk for the vehicle
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("\033[?25h"); // Show the cursor
}

// Main function
int main() {
    srand(time(0));

    Vehicle v;
    init_vehicle(&v);

    while (1) {
        move_vehicle(&v);
        draw_vehicle(v);

        int key = getchar();

        if (key == 'w' || key == 'W') {
            v.dy = -SPEED;
        } else if (key =='s' || key == 'S') {
            v.dy = SPEED;
        } else if (key == 'a' || key == 'A') {
            v.dx = -SPEED;
        } else if (key == 'd' || key == 'D') {
            v.dx = SPEED;
        }

        usleep(DELAY);
    }

    return 0;
}