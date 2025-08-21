//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

// Define vehicle structure
typedef struct {
    int x, y;
    int speed;
    int direction;
} Vehicle;

// Initialize vehicle
void init_vehicle(Vehicle *v) {
    v->x = rand() % WIDTH;
    v->y = rand() % HEIGHT;
    v->speed = rand() % 5 + 1;
    v->direction = rand() % 2;
}

// Move vehicle
void move_vehicle(Vehicle *v) {
    if (v->direction) {
        v->y++;
    } else {
        v->y--;
    }
    v->x = (v->x + 1) % WIDTH;
}

// Draw vehicle
void draw_vehicle(Vehicle v) {
    printf("\033[H\033[2J");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == v.y && j == v.x) {
                printf("\033[31mX\033[0m");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL));
    Vehicle vehicle;
    init_vehicle(&vehicle);

    while (1) {
        move_vehicle(&vehicle);
        draw_vehicle(vehicle);
        usleep(100000);
    }

    return 0;
}