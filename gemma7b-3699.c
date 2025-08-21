//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_Cars 10

typedef struct Car {
    int position;
    int direction;
    int speed;
} Car;

void initialize_cars(Car *cars) {
    for (int i = 0; i < MAX_Cars; i++) {
        cars[i].position = 0;
        cars[i].direction = 1;
        cars[i].speed = rand() % 5 + 1;
    }
}

void simulate_traffic_flow(Car *cars) {
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < MAX_Cars; i++) {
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
            cars[i].speed--;
            if (cars[i].speed <= 0) {
                cars[i].speed = rand() % 5 + 1;
            }
        }
    }
}

int main() {
    Car cars[MAX_Cars];
    initialize_cars(cars);
    simulate_traffic_flow(cars);

    return 0;
}