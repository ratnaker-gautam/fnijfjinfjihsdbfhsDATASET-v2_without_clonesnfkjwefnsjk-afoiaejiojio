//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 50
#define NUM_ROADS 4
#define ROAD_LENGTH 50

typedef struct {
    int id;
    int position;
    int speed;
} Car;

void simulate_traffic(Car cars[]) {
    int i, j, k;

    for (i = 0; i < NUM_CARS; i++) {
        cars[i].position = 0;
        cars[i].speed = rand() % 10 + 1;
    }

    while (1) {
        for (i = 0; i < NUM_CARS; i++) {
            cars[i].position += cars[i].speed;

            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position -= ROAD_LENGTH;

                for (j = 0; j < NUM_ROADS; j++) {
                    if (j != (i % NUM_ROADS)) {
                        for (k = 0; k < NUM_CARS; k++) {
                            if (cars[k].position <= cars[i].position && cars[k].position + 5 > cars[i].position) {
                                cars[i].speed = rand() % 5 + 5;
                                break;
                            }
                        }

                        if (k == NUM_CARS) {
                            cars[i].speed += 2;
                        }
                    }
                }
            }
        }

        for (i = 0; i < NUM_CARS; i++) {
            if (cars[i].position == 0) {
                cars[i].speed = rand() % 10 + 1;
            }
        }

        usleep(100000); // Simulation pause for 100ms
    }
}

int main() {
    Car cars[NUM_CARS];

    srand(time(NULL));

    simulate_traffic(cars);

    return 0;
}