//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: imaginative
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 100

typedef struct Car {
    int x, y, direction, speed;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].y = rand() % ROAD_LENGTH;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5;
    }
}

void move_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].x++;
                break;
            case 1:
                cars[i].x--;
                break;
            case 2:
                cars[i].y++;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        cars[i].x = (cars[i].x < 0) ? ROAD_LENGTH - 1 : (cars[i].x >= ROAD_LENGTH) ? 0 : cars[i].x;
        cars[i].y = (cars[i].y < 0) ? ROAD_LENGTH - 1 : (cars[i].y >= ROAD_LENGTH) ? 0 : cars[i].y;
    }
}

void print_traffic_flow() {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            int is_occupied = 0;
            for (int k = 0; k < MAX_CARS; k++) {
                if (cars[k].x == i && cars[k].y == j) {
                    is_occupied = 1;
                }
            }

            if (is_occupied) {
                printf("O ");
            } else {
                printf("  ");
            }
        }

        printf("\n");
    }
}

int main() {
    initialize_cars();
    move_cars();
    print_traffic_flow();

    return 0;
}