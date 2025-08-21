//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 20
#define ROAD_LENGTH 100
#define MAX_SPEED 10
#define MIN_SPEED 1

int road_lengths[NUM_ROADS];
int num_cars_on_road[NUM_ROADS];
int car_speeds[NUM_ROADS][NUM_CARS];

void init_roads() {
    int i, j;
    for (i = 0; i < NUM_ROADS; i++) {
        road_lengths[i] = rand() % ROAD_LENGTH + 1;
        num_cars_on_road[i] = 0;
        for (j = 0; j < NUM_CARS; j++) {
            car_speeds[i][j] = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        }
    }
}

void add_car(int road_num, int speed) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        if (num_cars_on_road[road_num] == 0 || car_speeds[road_num][i] > speed) {
            car_speeds[road_num][i] = speed;
            num_cars_on_road[road_num]++;
            return;
        }
    }
}

void print_road(int road_num) {
    int i;
    printf("Road %d: ", road_num);
    for (i = 0; i < num_cars_on_road[road_num]; i++) {
        printf("%d ", car_speeds[road_num][i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init_roads();

    int road_num, car_num, speed;
    while (1) {
        printf("Enter road number: ");
        scanf("%d", &road_num);
        printf("Enter car number: ");
        scanf("%d", &car_num);
        printf("Enter car speed: ");
        scanf("%d", &speed);

        add_car(road_num, speed);
        print_road(road_num);
    }

    return 0;
}