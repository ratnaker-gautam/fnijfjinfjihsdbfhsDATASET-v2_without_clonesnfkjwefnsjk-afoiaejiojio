//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 100

struct road {
    int length;
    int speed_limit;
    int cars_passed;
};

struct car {
    int speed;
    int position;
    int time_left;
};

void generate_roads(struct road roads[]) {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].speed_limit = rand() % 50 + 1;
        roads[i].cars_passed = 0;
    }
}

void generate_cars(struct car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].speed = rand() % 50 + 1;
        cars[i].position = 0;
        cars[i].time_left = rand() % MAX_TIME + 1;
    }
}

void move_cars(struct car cars[], struct road roads[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].time_left > 0) {
            int distance = cars[i].speed * roads[i].speed_limit;
            if (distance > roads[i].length - cars[i].position) {
                distance = roads[i].length - cars[i].position;
            }
            cars[i].position += distance;
            roads[i].cars_passed++;
            cars[i].time_left--;
        }
    }
}

int main() {
    srand(time(NULL));

    struct road roads[MAX_ROADS];
    generate_roads(roads);

    int num_cars;
    printf("Enter the number of cars: ");
    scanf("%d", &num_cars);

    struct car cars[MAX_CARS];
    generate_cars(cars, num_cars);

    int time = 0;
    while (time < MAX_TIME) {
        move_cars(cars, roads, num_cars);
        time++;
    }

    for (int i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: %d cars passed, average speed %d\n", i, roads[i].cars_passed, roads[i].cars_passed / time);
    }

    return 0;
}