//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 1000
#define NUM_CARS 50
#define MAX_SPEED 10
#define MIN_SPEED 1
#define AVG_SPEED (MAX_SPEED + MIN_SPEED) / 2

typedef struct car_t {
    int id;
    int speed;
    int position;
} car_t;

void init_cars(car_t cars[]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].position = rand() % ROAD_LENGTH;
    }
}

void print_road(car_t cars[]) {
    int i;
    for (i = 0; i < ROAD_LENGTH; i++) {
        if (i == 0 || i == ROAD_LENGTH - 1) {
            printf("~");
        } else {
            int j;
            for (j = 0; j < NUM_CARS; j++) {
                if (cars[j].position == i) {
                    printf("%d", cars[j].id);
                }
            }
        }
        printf("\n");
    }
}

void move_cars(car_t cars[]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = 0;
        }
    }
}

int main() {
    car_t cars[NUM_CARS];
    init_cars(cars);

    int i;
    while (1) {
        system("clear");
        print_road(cars);
        move_cars(cars);
        for (i = 0; i < NUM_CARS; i++) {
            printf("%d: %d mph\n", cars[i].id, cars[i].speed);
        }
        sleep(1);
    }

    return 0;
}