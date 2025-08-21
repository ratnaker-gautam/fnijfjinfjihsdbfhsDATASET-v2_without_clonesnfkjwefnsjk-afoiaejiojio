//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_DELAY 5

struct road {
    int length;
    int speed_limit;
    int num_cars;
};

struct car {
    int id;
    int position;
    int speed;
};

void init_roads(struct road* roads) {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].speed_limit = rand() % 10 + 1;
        roads[i].num_cars = 0;
    }
}

void init_cars(struct car* cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = rand() % 10 + 1;
    }
}

void move_cars(struct road* roads, struct car* cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        int road_id = cars[i].position / roads[cars[i].position % MAX_ROADS].length;
        int position = cars[i].position % roads[road_id].length;
        int speed = cars[i].speed;

        if (position + speed > roads[road_id].length) {
            position = roads[road_id].length;
        }

        cars[i].position += speed;

        if (cars[i].position >= roads[road_id].length) {
            cars[i].position = 0;
        }
    }
}

void print_roads(struct road* roads, int num_cars) {
    for (int i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: ", i);
        for (int j = 0; j < roads[i].length; j++) {
            if (j < num_cars && roads[i].num_cars > 0) {
                printf("C");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void print_cars(struct car* cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        printf("Car %d at position %d\n", cars[i].id, cars[i].position);
    }
}

int main() {
    srand(time(NULL));

    struct road roads[MAX_ROADS];
    init_roads(roads);

    struct car cars[MAX_CARS];
    init_cars(cars);

    int num_cars = 0;

    while (num_cars < MAX_CARS) {
        int road_id = rand() % MAX_ROADS;
        if (roads[road_id].num_cars < roads[road_id].length) {
            cars[num_cars].position = rand() % roads[road_id].length;
            roads[road_id].num_cars++;
            num_cars++;
        }
    }

    int delay = 0;

    while (1) {
        move_cars(roads, cars, num_cars);

        if (delay == 0) {
            print_roads(roads, num_cars);
            print_cars(cars, num_cars);
            delay = rand() % MAX_DELAY + 1;
        } else {
            delay--;
        }
    }

    return 0;
}