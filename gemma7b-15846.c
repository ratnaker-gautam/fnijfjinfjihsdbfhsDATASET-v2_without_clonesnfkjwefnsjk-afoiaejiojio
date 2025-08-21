//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 20
#define ROAD_LENGTH 100

#define GREEN_LIGHT 0
#define YELLOW_LIGHT 1
#define RED_LIGHT 2

typedef struct Car {
    int position;
    int direction;
    int lane;
    int speed;
    int status;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = 0;
        cars[i].direction = 1;
        cars[i].lane = 0;
        cars[i].speed = 10;
        cars[i].status = GREEN_LIGHT;
    }
}

void simulate_traffic_flow() {
    time_t t;
    srand(time(NULL));

    t = time(NULL);
    while (time(NULL) - t < 30) {
        for (int i = 0; i < MAX_CARS; i++) {
            switch (cars[i].status) {
                case GREEN_LIGHT:
                    cars[i].position++;
                    if (cars[i].position >= ROAD_LENGTH) {
                        cars[i].status = RED_LIGHT;
                    }
                    break;
                case YELLOW_LIGHT:
                    cars[i].speed /= 2;
                    break;
                case RED_LIGHT:
                    cars[i].direction *= -1;
                    cars[i].position = 0;
                    cars[i].status = GREEN_LIGHT;
                    break;
            }
        }

        t = time(NULL);
    }
}

int main() {
    initialize_cars();
    simulate_traffic_flow();

    return 0;
}