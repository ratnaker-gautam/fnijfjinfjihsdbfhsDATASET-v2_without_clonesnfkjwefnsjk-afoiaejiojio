//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100

typedef struct {
    int road;
    int speed;
    int direction;
    int position;
} Car;

int roads[NUM_ROADS];
Car cars[NUM_CARS];

void init_roads() {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i] = rand() % 2? -1 : 1;
    }
}

void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].road = rand() % NUM_ROADS;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 2? -1 : 1;
        cars[i].position = rand() % 100;
    }
}

void move_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        int new_position = cars[i].position + cars[i].speed * cars[i].direction;

        if (new_position >= 100) {
            cars[i].road = -1;
        } else if (new_position <= 0) {
            cars[i].road = -1;
        } else {
            cars[i].position = new_position;
        }
    }
}

void print_roads() {
    for (int i = 0; i < NUM_ROADS; i++) {
        printf("%d ", roads[i]);
    }
    printf("\n");
}

void print_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].road!= -1) {
            printf("%d ", cars[i].road);
        } else {
            printf("-1 ");
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    init_roads();
    init_cars();

    int num_steps = 0;

    while (1) {
        move_cars();

        if (num_steps % 10 == 0) {
            printf("Step %d:\n", num_steps);
            print_roads();
            print_cars();
        }

        num_steps++;
    }

    return 0;
}