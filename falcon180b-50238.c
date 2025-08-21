//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 1000

typedef struct {
    int id;
    int road;
    int speed;
    int time_left;
} car_t;

typedef struct {
    int length;
    int capacity;
    car_t cars[MAX_CARS];
} road_t;

road_t roads[MAX_ROADS];

void init_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].capacity = rand() % (roads[i].length * 2) + 1;
    }
}

void add_car(int road, int speed) {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        if (roads[road].cars[i].id == 0) {
            roads[road].cars[i].id = rand() % 1000 + 1;
            roads[road].cars[i].road = road;
            roads[road].cars[i].speed = speed;
            roads[road].cars[i].time_left = rand() % MAX_TIME + 1;
            return;
        }
    }
}

void move_cars() {
    int i, j;
    for (i = 0; i < MAX_ROADS; i++) {
        for (j = 0; j < MAX_CARS; j++) {
            if (roads[i].cars[j].id!= 0 && roads[i].cars[j].time_left > 0) {
                roads[i].cars[j].time_left--;
                if (roads[i].cars[j].time_left == 0) {
                    roads[i].cars[j].id = 0;
                }
            }
        }
    }
}

void print_roads() {
    int i, j;
    for (i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: ", i);
        for (j = 0; j < MAX_CARS; j++) {
            if (roads[i].cars[j].id!= 0) {
                printf("%d ", roads[i].cars[j].id);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_roads();
    int road, speed;
    while (1) {
        printf("Enter road number and car speed: ");
        scanf("%d %d", &road, &speed);
        add_car(road, speed);
    }
    return 0;
}