//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_TRAFFIC_LIGHT_TIME 5
#define MAX_CARS 10

typedef struct Car {
    int position;
    int direction;
    int speed;
    int lane;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = 0;
        cars[i].direction = 1;
        cars[i].speed = 1;
        cars[i].lane = 0;
    }
}

void simulateTrafficFlow() {
    time_t t = time(NULL);
    int time = 0;

    while (time < MAX_TRAFFIC_LIGHT_TIME) {
        for (int i = 0; i < MAX_CARS; i++) {
            cars[i].position += cars[i].speed * time / MAX_TRAFFIC_LIGHT_TIME;
            if (cars[i].position >= 100) {
                cars[i].direction = -1;
            } else if (cars[i].position <= 0) {
                cars[i].direction = 1;
            }
        }

        time++;
        sleep(1);
    }
}

int main() {
    initializeCars();
    simulateTrafficFlow();

    return 0;
}