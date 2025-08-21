//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100

int num_roads = 0;
int num_cars = 0;

struct car {
    int id;
    int speed;
    int direction;
};

struct road {
    int id;
    int length;
    int speed_limit;
};

struct car cars[MAX_CARS];
struct road roads[MAX_ROADS];

void initialize_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].speed = 0;
        cars[i].direction = 0;
    }
}

void initialize_roads() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i;
        roads[i].length = 100;
        roads[i].speed_limit = 30;
    }
}

void simulate() {
    srand(time(NULL));

    initialize_cars();
    initialize_roads();

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].speed = rand() % 50 + 1;
        cars[i].direction = rand() % 2;
    }

    while (num_cars > 0) {
        int num_collisions = 0;

        for (int i = 0; i < num_cars; i++) {
            struct car car1 = cars[i];
            struct car car2 = cars[(i + 1) % num_cars];

            if (car1.speed == car2.speed && car1.direction == car2.direction) {
                num_collisions++;
            }
        }

        printf("Number of collisions: %d\n", num_collisions);

        for (int i = 0; i < num_cars; i++) {
            struct car car1 = cars[i];
            struct car car2 = cars[(i + 1) % num_cars];

            if (car1.speed == car2.speed && car1.direction == car2.direction) {
                int distance = abs(car1.speed - car2.speed) * car1.speed;

                if (distance < (roads[car1.direction].length - (car1.speed + car2.speed))) {
                    car1.speed = 0;
                    car2.speed = 0;
                    num_cars--;
                } else {
                    int collision_distance = distance - (roads[car1.direction].length - (car1.speed + car2.speed));

                    if (collision_distance > 0) {
                        car1.speed = collision_distance;
                        car2.speed = collision_distance;
                    } else {
                        car1.speed = 0;
                        car2.speed = 0;
                        num_cars--;
                    }
                }
            }
        }
    }
}

int main() {
    simulate();

    return 0;
}