//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MAX_TIME 1000
#define SPEED_LIMIT 50

struct road {
    int length;
    int capacity;
    int cars;
};

struct car {
    int speed;
    int position;
    int road;
};

void init_roads(struct road* roads) {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 1000 + 1;
        roads[i].capacity = rand() % 1000 + 1;
        roads[i].cars = 0;
    }
}

void init_cars(struct car* cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].speed = rand() % (SPEED_LIMIT+1);
        cars[i].position = 0;
        cars[i].road = rand() % MAX_ROADS;
    }
}

void move_cars(struct car* cars, struct road* roads, int dt) {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].road >= 0) {
            int distance = cars[i].speed * dt;
            if (distance > roads[cars[i].road].length - cars[i].position) {
                distance = roads[cars[i].road].length - cars[i].position;
            }
            cars[i].position += distance;
            if (cars[i].position >= roads[cars[i].road].length) {
                cars[i].road = -1;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    struct road roads[MAX_ROADS];
    init_roads(roads);

    struct car cars[MAX_CARS];
    int num_cars = rand() % MAX_CARS + 1;
    init_cars(cars, num_cars);

    int dt = 100;
    int t = 0;

    while (t < MAX_TIME) {
        move_cars(cars, roads, dt);
        t += dt;

        for (int i = 0; i < MAX_ROADS; i++) {
            int num_cars_on_road = 0;
            for (int j = 0; j < MAX_CARS; j++) {
                if (cars[j].road == i && cars[j].position < roads[i].length) {
                    num_cars_on_road++;
                }
            }
            printf("%d cars on road %d\n", num_cars_on_road, i);
        }
    }

    return 0;
}