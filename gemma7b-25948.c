//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define NUM_LANE 3
#define NUM_CARS 5

typedef struct Car {
    int lane;
    int speed;
    int position;
} Car;

Car cars[NUM_CARS];

void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position++;
        if (cars[i].position >= NUM_LANE * 10) {
            cars[i].position = 0;
        }
    }
}

void draw_traffic_flow() {
    for (int i = 0; i < NUM_LANE; i++) {
        for (int j = 0; j < NUM_CARS; j++) {
            if (cars[j].lane == i) {
                printf("C");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANE;
        cars[i].speed = rand() % 5;
        cars[i].position = rand() % NUM_LANE * 10;
    }

    while (1) {
        update_cars();
        draw_traffic_flow();
        sleep(1);
    }

    return 0;
}