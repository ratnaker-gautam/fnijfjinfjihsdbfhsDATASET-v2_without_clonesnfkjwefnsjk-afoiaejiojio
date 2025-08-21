//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 50
#define MAX_DELAY 5

struct road {
    int length;
    int num_cars;
    int delay;
    int speed_limit;
};

void init_road(struct road *r, int length, int speed_limit) {
    r->length = length;
    r->num_cars = 0;
    r->delay = 0;
    r->speed_limit = speed_limit;
}

void add_car(struct road *r) {
    if (r->num_cars >= r->length) {
        printf("Road is full!\n");
        return;
    }
    r->num_cars++;
    printf("A car has joined the road.\n");
}

void remove_car(struct road *r) {
    if (r->num_cars == 0) {
        printf("There are no cars on the road.\n");
        return;
    }
    r->num_cars--;
    printf("A car has left the road.\n");
}

void update_road(struct road *r, int delay) {
    r->delay = delay;
}

int main() {
    srand(time(NULL));

    struct road roads[NUM_ROADS];

    for (int i = 0; i < NUM_ROADS; i++) {
        int length = rand() % 101 + 100;
        int speed_limit = rand() % 61 + 40;
        init_road(&roads[i], length, speed_limit);
    }

    int num_cars = 0;

    while (num_cars < NUM_CARS) {
        int road_index = rand() % NUM_ROADS;
        struct road *road = &roads[road_index];

        if (road->num_cars < road->length) {
            add_car(road);
            num_cars++;
        }
    }

    int total_delay = 0;

    for (int i = 0; i < NUM_ROADS; i++) {
        struct road *road = &roads[i];
        int avg_speed = (road->speed_limit * road->length) / road->num_cars;

        if (avg_speed > 0) {
            int travel_time = road->length / avg_speed;
            int delay = travel_time - road->delay;

            if (delay > MAX_DELAY) {
                printf("Traffic jam on road %d!\n", i + 1);
            } else {
                printf("Road %d has a delay of %d seconds.\n", i + 1, delay);
            }

            total_delay += delay;
        } else {
            printf("Road %d is empty.\n", i + 1);
        }
    }

    printf("Average delay: %d seconds\n", total_delay / NUM_ROADS);

    return 0;
}