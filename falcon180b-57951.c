//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_WIDTH 5
#define ROAD_HEIGHT 5
#define JAM_THRESHOLD 4
#define NUM_ROADS 5
#define NUM_CARS 10

void draw_road(int road_num) {
    printf("+--");
    for (int i = 0; i < ROAD_WIDTH - 2; i++) {
        printf("--+");
    }
    printf("\n");
}

void draw_car(int road_num, int car_num) {
    printf("|   ");
    for (int i = 0; i < ROAD_WIDTH - 2; i++) {
        if (i == car_num) {
            printf("X  ");
        } else {
            printf("   ");
        }
    }
    printf("|\n");
}

void draw_traffic(int *roads, int *cars) {
    for (int i = 0; i < NUM_ROADS; i++) {
        draw_road(i);
        for (int j = 0; j < NUM_CARS; j++) {
            if (roads[i] == cars[j]) {
                draw_car(i, j);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int roads[NUM_ROADS] = {0};
    int cars[NUM_CARS] = {0};

    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i] = i;
    }

    for (int i = 0; i < NUM_CARS; i++) {
        cars[i] = rand() % NUM_ROADS;
    }

    while (1) {
        system("clear");
        draw_traffic(roads, cars);
        for (int i = 0; i < NUM_ROADS; i++) {
            if (roads[i] < JAM_THRESHOLD) {
                roads[i]++;
            } else {
                roads[i] = 0;
            }
        }
        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i] < JAM_THRESHOLD) {
                cars[i]++;
            } else {
                cars[i] = 0;
            }
        }
        usleep(50000);
    }

    return 0;
}