//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 100
#define MAP_HEIGHT 100
#define NUM_VEHICLES 100

typedef struct {
    int x, y;
    int speed;
    int direction; // 0 = up, 1 = right, 2 = down, 3 = left
} Vehicle;

void initialize_map(Vehicle* vehicles, int num_vehicles) {
    for (int i = 0; i < num_vehicles; i++) {
        vehicles[i].x = rand() % MAP_WIDTH;
        vehicles[i].y = rand() % MAP_HEIGHT;
        vehicles[i].speed = rand() % 10 + 1;
        vehicles[i].direction = rand() % 4;
    }
}

void update_map(Vehicle* vehicles, int num_vehicles) {
    for (int i = 0; i < num_vehicles; i++) {
        switch (vehicles[i].direction) {
            case 0: // up
                vehicles[i].y -= vehicles[i].speed;
                if (vehicles[i].y < 0) {
                    vehicles[i].y = MAP_HEIGHT - 1;
                }
                break;
            case 1: // right
                vehicles[i].x += vehicles[i].speed;
                if (vehicles[i].x > MAP_WIDTH - 1) {
                    vehicles[i].x = 0;
                }
                break;
            case 2: // down
                vehicles[i].y += vehicles[i].speed;
                if (vehicles[i].y > MAP_HEIGHT - 1) {
                    vehicles[i].y = 0;
                }
                break;
            case 3: // left
                vehicles[i].x -= vehicles[i].speed;
                if (vehicles[i].x < 0) {
                    vehicles[i].x = MAP_WIDTH - 1;
                }
                break;
        }
    }
}

void render_map(Vehicle* vehicles, int num_vehicles) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            int found = 0;
            for (int i = 0; i < num_vehicles; i++) {
                if (vehicles[i].x == x && vehicles[i].y == y) {
                    printf("X");
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Vehicle vehicles[NUM_VEHICLES];

    initialize_map(vehicles, NUM_VEHICLES);

    while (1) {
        update_map(vehicles, NUM_VEHICLES);
        render_map(vehicles, NUM_VEHICLES);
    }

    return 0;
}