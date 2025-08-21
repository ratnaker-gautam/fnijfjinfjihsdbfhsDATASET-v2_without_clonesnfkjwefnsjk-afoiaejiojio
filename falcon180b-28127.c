//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10
#define MAX_SPEED 10
#define MIN_SPEED 1
#define AVG_SPEED 5

typedef struct car_t {
    int speed;
    int position;
    int direction;
} car_t;

car_t cars[NUM_CARS];

void init_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].direction = (rand() % 2)? 1 : -1;
    }
}

void move_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].direction * cars[i].speed;
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = 0;
        } else if (cars[i].position < 0) {
            cars[i].position = ROAD_LENGTH - 1;
        }
    }
}

int main() {
    srand(time(NULL));
    init_cars();

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        printf("Press q to quit\n");

        move_cars();

        int i;
        for (i = 0; i < NUM_CARS; i++) {
            printf("%c", (cars[i].direction == 1)? '>' : '<');
        }
        printf("\n");

        fflush(stdout);
        usleep(100000);
    }

    return 0;
}