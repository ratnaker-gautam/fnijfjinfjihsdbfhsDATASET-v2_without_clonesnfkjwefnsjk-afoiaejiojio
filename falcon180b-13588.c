//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LANE_COUNT 4
#define MAX_CARS 100

struct car {
    int id;
    int lane;
    int speed;
    int position;
};

void generate_car(struct car* car, int id, int lane, int speed) {
    car->id = id;
    car->lane = lane;
    car->speed = speed;
    car->position = 0;
}

int move_car(struct car* car) {
    car->position += car->speed;
    if (car->position >= 100) {
        printf("Car %d has reached the end of the road.\n", car->id);
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));

    struct car cars[MAX_CARS];
    int car_count = 0;

    for (int i = 0; i < LANE_COUNT; i++) {
        for (int j = 0; j < 10; j++) {
            generate_car(&cars[car_count], car_count + 1, i, rand() % 11);
            car_count++;
        }
    }

    int max_lane_speed = 0;

    while (car_count > 0) {
        for (int i = 0; i < LANE_COUNT; i++) {
            max_lane_speed = 0;

            for (int j = 0; j < car_count; j++) {
                if (cars[j].lane == i && cars[j].speed > max_lane_speed) {
                    max_lane_speed = cars[j].speed;
                }
            }

            printf("Lane %d speed limit: %d\n", i + 1, max_lane_speed);
        }

        for (int i = 0; i < car_count; i++) {
            if (move_car(&cars[i])) {
                car_count--;
            }
        }
    }

    return 0;
}