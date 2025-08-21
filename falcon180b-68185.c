//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 50
#define MAX_WAITING_TIME 10

typedef struct {
    int road_index;
    int direction;
    int waiting_time;
} car_t;

car_t cars[MAX_CARS];
int num_cars = 0;

void init_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].road_index = rand() % MAX_ROADS;
        cars[i].direction = rand() % 2;
        cars[i].waiting_time = rand() % MAX_WAITING_TIME;
    }
}

void move_cars() {
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].waiting_time > 0) {
            cars[i].waiting_time--;
        } else {
            if (cars[i].direction == 0) {
                if (cars[i].road_index > 0) {
                    printf("Car %d moves from road %d to road %d\n", i+1, cars[i].road_index, cars[i].road_index-1);
                    cars[i].road_index--;
                } else {
                    printf("Car %d reaches destination\n", i+1);
                    num_cars--;
                }
            } else {
                if (cars[i].road_index < MAX_ROADS-1) {
                    printf("Car %d moves from road %d to road %d\n", i+1, cars[i].road_index, cars[i].road_index+1);
                    cars[i].road_index++;
                } else {
                    printf("Car %d reaches destination\n", i+1);
                    num_cars--;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_cars();

    while (num_cars > 0) {
        move_cars();
        printf("\n");
        sleep(1);
    }

    return 0;
}