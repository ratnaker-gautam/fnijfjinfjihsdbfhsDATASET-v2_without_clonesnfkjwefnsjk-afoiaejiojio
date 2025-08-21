//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define MAX_CARS 10

typedef struct Car {
    int lane;
    int speed;
    int position;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % NUM_LANE;
        cars[i].speed = rand() % 5 + 1;
        cars[i].position = rand() % 100;
    }
}

void simulate_traffic() {
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < MAX_CARS; i++) {
            cars[i].position += cars[i].speed;

            if (cars[i].position >= 100) {
                cars[i].position = 0;
            }

            switch (cars[i].lane) {
                case 0:
                    printf("Car %d is on lane 0, position %d, speed %d\n", i, cars[i].position, cars[i].speed);
                    break;
                case 1:
                    printf("Car %d is on lane 1, position %d, speed %d\n", i, cars[i].position, cars[i].speed);
                    break;
                case 2:
                    printf("Car %d is on lane 2, position %d, speed %d\n", i, cars[i].position, cars[i].speed);
                    break;
            }
        }

        printf("\n");
    }
}

int main() {
    initialize_cars();
    simulate_traffic();

    return 0;
}