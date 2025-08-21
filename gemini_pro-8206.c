//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_VEHICLES 100
#define MAX_SPEED 10

typedef struct {
    int x, y;
    int speed;
    int direction;  // 0: up, 1: right, 2: down, 3: left
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int num_vehicles = 0;

void init_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].x = rand() % 100;
        vehicles[i].y = rand() % 100;
        vehicles[i].speed = rand() % MAX_SPEED;
        vehicles[i].direction = rand() % 4;
    }
}

void update_vehicles() {
    for (int i = 0; i < num_vehicles; i++) {
        switch (vehicles[i].direction) {
            case 0:  // up
                vehicles[i].y -= vehicles[i].speed;
                if (vehicles[i].y < 0) {
                    vehicles[i].y = 99;
                }
                break;
            case 1:  // right
                vehicles[i].x += vehicles[i].speed;
                if (vehicles[i].x > 99) {
                    vehicles[i].x = 0;
                }
                break;
            case 2:  // down
                vehicles[i].y += vehicles[i].speed;
                if (vehicles[i].y > 99) {
                    vehicles[i].y = 0;
                }
                break;
            case 3:  // left
                vehicles[i].x -= vehicles[i].speed;
                if (vehicles[i].x < 0) {
                    vehicles[i].x = 99;
                }
                break;
        }
    }
}

void draw_vehicles() {
    for (int i = 0; i < num_vehicles; i++) {
        printf("(%d, %d)\n", vehicles[i].x, vehicles[i].y);
    }
}

int main() {
    srand(time(NULL));
    init_vehicles();

    while (1) {
        update_vehicles();
        draw_vehicles();
        sleep(1);
    }

    return 0;
}