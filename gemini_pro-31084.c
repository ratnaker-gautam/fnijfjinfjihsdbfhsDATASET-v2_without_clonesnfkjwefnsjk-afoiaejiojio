//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_SPEED 10
#define MIN_SPEED 1

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];

void init_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].x = rand() % 1000;
        vehicles[i].y = rand() % 1000;
        vehicles[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
        vehicles[i].direction = rand() % 4;
    }
}

void update_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        switch (vehicles[i].direction) {
            case 0:  // North
                vehicles[i].y -= vehicles[i].speed;
                break;
            case 1:  // East
                vehicles[i].x += vehicles[i].speed;
                break;
            case 2:  // South
                vehicles[i].y += vehicles[i].speed;
                break;
            case 3:  // West
                vehicles[i].x -= vehicles[i].speed;
                break;
        }

        // Check for collisions
        for (int j = i + 1; j < MAX_VEHICLES; j++) {
            if (vehicles[i].x == vehicles[j].x && vehicles[i].y == vehicles[j].y) {
                // Collision!
                vehicles[i].speed = 0;
                vehicles[j].speed = 0;
            }
        }
    }
}

void draw_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        printf("Vehicle %d: (%d, %d)\n", i, vehicles[i].x, vehicles[i].y);
    }
}

int main() {
    srand(time(NULL));

    init_vehicles();

    for (int i = 0; i < 1000; i++) {
        update_vehicles();
        draw_vehicles();
    }

    return 0;
}