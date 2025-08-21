//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 1000
#define ROAD_WIDTH 1000

#define VEHICLE_LENGTH 10
#define VEHICLE_WIDTH 10

#define SPEED 10

typedef struct {
    int x;
    int y;
} position_t;

typedef struct {
    position_t pos;
    int speed;
} vehicle_t;

vehicle_t vehicles[10000];
int vehicle_count = 0;

int main() {
    // Initialize the road and vehicles
    for (int i = 0; i < ROAD_WIDTH; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            vehicles[i * ROAD_LENGTH + j].pos.x = j;
            vehicles[i * ROAD_LENGTH + j].pos.y = i;
            vehicles[i * ROAD_LENGTH + j].speed = 0;
        }
    }

    // Initialize the vehicles
    srand(time(NULL));
    for (int i = 0; i < vehicle_count; i++) {
        int x = rand() % ROAD_WIDTH;
        int y = rand() % ROAD_LENGTH;
        vehicles[i].pos.x = x;
        vehicles[i].pos.y = y;
        vehicles[i].speed = rand() % (SPEED * 2) - SPEED;
    }

    // Simulate the traffic flow
    for (int i = 0; i < 100000; i++) {
        for (int j = 0; j < vehicle_count; j++) {
            int dx = vehicles[j].pos.x - vehicles[(j + 1) % vehicle_count].pos.x;
            int dy = vehicles[j].pos.y - vehicles[(j + 1) % vehicle_count].pos.y;
            int distance = abs(dx) + abs(dy);
            int collisions = 0;
            for (int k = 0; k < vehicle_count; k++) {
                if (k!= j && distance <= (int)(VEHICLE_WIDTH / 2)) {
                    collisions++;
                }
            }
            if (collisions > 0) {
                vehicles[j].speed = 0;
                vehicles[j].pos.x = vehicles[(j + 1) % vehicle_count].pos.x;
                vehicles[j].pos.y = vehicles[(j + 1) % vehicle_count].pos.y;
            } else {
                vehicles[j].pos.x += vehicles[j].speed * dx / SPEED;
                vehicles[j].pos.y += vehicles[j].speed * dy / SPEED;
            }
        }
    }

    // Output the results
    for (int i = 0; i < ROAD_WIDTH; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            if (i == 0 || i == ROAD_WIDTH - 1 || j == 0 || j == ROAD_LENGTH - 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }

    return 0;
}