//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 50
#define TIME_STEP 1000

struct Road {
    int length;
    int speed_limit;
    int num_cars;
};

struct Car {
    int id;
    int position;
    int speed;
};

void init_road(struct Road *road, int length, int speed_limit) {
    road->length = length;
    road->speed_limit = speed_limit;
    road->num_cars = 0;
}

void init_car(struct Car *car, int id, int speed, int position) {
    car->id = id;
    car->position = position;
    car->speed = speed;
}

void move_car(struct Car *car) {
    if (car->speed < car->position - car->position % car->speed) {
        car->position += car->speed;
    } else {
        car->position += car->position % car->speed;
    }
}

void add_car(struct Road *road, struct Car *car) {
    road->num_cars++;
}

void remove_car(struct Road *road, struct Car *car) {
    road->num_cars--;
}

int main() {
    srand(time(NULL));

    struct Road roads[NUM_ROADS];
    struct Car cars[NUM_CARS];

    for (int i = 0; i < NUM_ROADS; i++) {
        int length = rand() % 1000 + 1000;
        int speed_limit = rand() % 100 + 50;
        init_road(&roads[i], length, speed_limit);
    }

    for (int i = 0; i < NUM_CARS; i++) {
        int id = i + 1;
        int speed = rand() % 100 + 50;
        int position = rand() % roads[0].length + 1;
        init_car(&cars[i], id, speed, position);
        add_car(&roads[0], &cars[i]);
    }

    while (1) {
        for (int i = 0; i < NUM_ROADS; i++) {
            printf("Road %d: ", i + 1);
            for (int j = 0; j < roads[i].num_cars; j++) {
                printf("%d ", roads[i].num_cars);
            }
            printf("\n");
        }

        for (int i = 0; i < NUM_CARS; i++) {
            move_car(&cars[i]);

            if (cars[i].position >= roads[0].length) {
                remove_car(&roads[0], &cars[i]);
                init_car(&cars[i], i + 1, rand() % 100 + 50, 1);
                add_car(&roads[0], &cars[i]);
            }
        }

        sleep(TIME_STEP);
    }

    return 0;
}