//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_ROAD_LENGTH 100

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct road {
    int length;
    int speed_limit;
    int num_cars;
    int cars[MAX_CARS];
};

void init_road(struct road *road, int length, int speed_limit) {
    road->length = length;
    road->speed_limit = speed_limit;
    road->num_cars = 0;
}

void add_car(struct road *road, int car_id, enum direction dir, int speed) {
    if (road->num_cars >= MAX_CARS) {
        printf("Road is full!\n");
        return;
    }

    road->cars[road->num_cars] = car_id;
    road->num_cars++;

    printf("Car %d added to road, traveling %d mph in %s direction.\n", car_id, speed, dir == UP? "up" : dir == DOWN? "down" : dir == LEFT? "left" : "right");
}

void remove_car(struct road *road, int car_id) {
    int i;

    for (i = 0; i < road->num_cars; i++) {
        if (road->cars[i] == car_id) {
            road->num_cars--;
            road->cars[i] = road->cars[road->num_cars];
            break;
        }
    }

    printf("Car %d removed from road.\n", car_id);
}

void move_cars(struct road *road, int delta_time) {
    int i;

    for (i = 0; i < road->num_cars; i++) {
        int car_speed = road->cars[i];
        enum direction car_dir = road->cars[i] >= 0? UP : DOWN;

        int new_pos = road->cars[i] * delta_time;

        if (car_dir == UP) {
            if (new_pos > road->length) {
                remove_car(road, road->cars[i]);
            } else {
                road->cars[i] = new_pos;
            }
        } else {
            if (new_pos < 0) {
                remove_car(road, road->cars[i]);
            } else {
                road->cars[i] = new_pos;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    struct road road1;
    init_road(&road1, 50, 25);

    add_car(&road1, rand() % MAX_CARS, UP, rand() % 26 + 5);
    add_car(&road1, rand() % MAX_CARS, DOWN, rand() % 26 + 5);

    int delta_time = 1000;

    while (1) {
        move_cars(&road1, delta_time);

        printf("Road 1 status:\n");
        printf("Length: %d\n", road1.length);
        printf("Speed limit: %d mph\n", road1.speed_limit);
        printf("Number of cars: %d\n", road1.num_cars);

        printf("\n");
        fflush(stdout);

        usleep(delta_time * 1000);
    }

    return 0;
}