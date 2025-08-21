//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 1000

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

void generate_roads(struct road* roads) {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 1000 + 1;
        roads[i].speed_limit = rand() % 100 + 1;
        roads[i].num_cars = 0;
    }
}

void generate_cars(struct car* cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].speed = rand() % 100 + 1;
    }
}

void update_car_position(struct car* car, int road_length, int speed) {
    car->position += speed;
    if (car->position >= road_length) {
        car->position -= road_length;
    }
}

void move_cars(struct road* roads, struct car* cars, int num_cars, int time) {
    for (int i = 0; i < num_cars; i++) {
        int road_id = rand() % MAX_ROADS;
        struct road* road = &roads[road_id];
        struct car* car = &cars[i];

        update_car_position(car, road->length, car->speed);

        if (road->num_cars < road->length) {
            road->num_cars++;
        } else {
            for (int j = 0; j < road->length; j++) {
                if (cars[road->num_cars - 1].position == j) {
                    road->num_cars--;
                    break;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    struct road roads[MAX_ROADS];
    generate_roads(roads);

    struct car cars[MAX_CARS];
    generate_cars(cars);

    int num_cars = rand() % MAX_CARS + 1;

    for (int i = 0; i < MAX_TIME; i++) {
        move_cars(roads, cars, num_cars, i);
    }

    return 0;
}