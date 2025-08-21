//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define MAX_ROADS 100
#define MAX_CARS 1000
#define ROAD_LENGTH 100

typedef struct {
    int road_num;
    int position;
} car;

typedef struct {
    int road_num;
    int start_pos;
    int end_pos;
} road;

car cars[MAX_CARS];
road roads[MAX_ROADS];

void init_roads() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].road_num = rand() % MAX_ROADS;
        roads[i].start_pos = rand() % ROAD_LENGTH;
        roads[i].end_pos = rand() % ROAD_LENGTH;
    }
}

void init_cars() {
    int i, j;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].road_num = rand() % MAX_ROADS;
        cars[i].position = rand() % ROAD_LENGTH;
    }
}

void print_roads() {
    int i, j;
    printf("Roads:\n");
    for (i = 0; i < MAX_ROADS; i++) {
        printf("Road %d:\n", i);
        printf("Start position: %d\n", roads[i].start_pos);
        printf("End position: %d\n", roads[i].end_pos);
        printf("\n");
    }
}

void print_cars() {
    int i, j;
    printf("Cars:\n");
    for (i = 0; i < MAX_CARS; i++) {
        printf("Car %d:\n", i);
        printf("Road: %d\n", cars[i].road_num);
        printf("Position: %d\n", cars[i].position);
        printf("\n");
    }
}

int main() {
    init_roads();
    init_cars();
    print_roads();
    print_cars();
    
    int i, j;
    for (i = 0; i < MAX_CARS; i++) {
        for (j = 0; j < MAX_CARS; j++) {
            if (cars[i].road_num == cars[j].road_num && cars[i].position <= cars[j].position) {
                int temp_pos = cars[i].position;
                cars[i].position = cars[j].position;
                cars[j].position = temp_pos;
            }
        }
    }
    
    print_cars();
    
    return 0;
}