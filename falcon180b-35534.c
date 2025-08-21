//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define NUM_LANES 4
#define LANE_WIDTH 10
#define ROAD_LENGTH 1000
#define MAX_SPEED 30
#define MIN_SPEED 10
#define AVG_SPEED 20
#define DELAY 100
#define RED_LIGHT_TIME 5000
#define GREEN_LIGHT_TIME 10000

int main() {
    int i, j;
    int road[ROAD_LENGTH];
    int light = GREEN_LIGHT_TIME;
    int timer = 0;
    int count = 0;

    srand(time(NULL));
    for (i = 0; i < ROAD_LENGTH; i++) {
        road[i] = 0;
    }

    while (1) {
        system("clear");
        for (i = 0; i < ROAD_LENGTH; i++) {
            for (j = 0; j < NUM_LANES; j++) {
                if (road[i] & (1 << j)) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        printf("Light: ");
        if (light == GREEN_LIGHT_TIME) {
            printf("Green\n");
        } else if (light == RED_LIGHT_TIME) {
            printf("Red\n");
        }

        if (timer == DELAY) {
            timer = 0;
            light = (light == GREEN_LIGHT_TIME)? RED_LIGHT_TIME : GREEN_LIGHT_TIME;
        } else {
            timer++;
        }

        for (i = 0; i < NUM_CARS; i++) {
            if (road[(i * ROAD_LENGTH) / NUM_CARS] & (1 << (rand() % NUM_LANES))) {
                if (light == GREEN_LIGHT_TIME) {
                    road[(i * ROAD_LENGTH) / NUM_CARS] ^= (1 << (rand() % NUM_LANES));
                }
            }
        }

        usleep(100000);
    }

    return 0;
}