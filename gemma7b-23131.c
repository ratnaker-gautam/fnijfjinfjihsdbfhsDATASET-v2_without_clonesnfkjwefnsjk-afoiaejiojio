//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define NUM_CARS 20

typedef struct Car {
    int lane;
    int speed;
    int position;
} Car;

Car cars[NUM_CARS];

void move_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position++;
        switch (cars[i].lane) {
            case 0:
                if (cars[i].position % 5 == 0) {
                    cars[i].lane++;
                }
                break;
            case 1:
                if (cars[i].position % 3 == 0) {
                    cars[i].lane++;
                }
                break;
            case 2:
                if (cars[i].position % 2 == 0) {
                    cars[i].lane++;
                }
                break;
        }
    }
}

void draw_traffic_flow() {
    for (int i = 0; i < NUM_CARS; i++) {
        switch (cars[i].lane) {
            case 0:
                printf("||----||\n");
                break;
            case 1:
                printf("||---||\n");
                break;
            case 2:
                printf("||--||\n");
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANE;
        cars[i].speed = rand() % 5 + 1;
        cars[i].position = rand() % 100;
    }

    while (1) {
        move_cars();
        draw_traffic_flow();
        sleep(1);
    }

    return 0;
}