//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void update_traffic_flow() {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 1:
                cars[i].position++;
                if (cars[i].position >= 10) {
                    cars[i].direction = -1;
                }
                break;
            case -1:
                cars[i].position--;
                if (cars[i].position <= 0) {
                    cars[i].direction = 1;
                }
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = rand() % 10;
        cars[i].direction = rand() % 2 - 1;
        cars[i].speed = rand() % 3 + 1;
    }

    while (1) {
        update_traffic_flow();
        printf("Traffic flow:\n");
        for (int i = 0; i < MAX_CARS; i++) {
            printf("Car %d: position %d, direction %d, speed %d\n", i + 1, cars[i].position, cars[i].direction, cars[i].speed);
        }
        sleep(1);
    }

    return 0;
}