//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define NUM_INTERSECTIONS 5
#define MAX_WAIT_TIME 10

typedef struct {
    int num_cars;
    int wait_time;
} Road;

void init_road(Road *road) {
    road->num_cars = 0;
    road->wait_time = 0;
}

void add_car_to_road(Road *road) {
    road->num_cars++;
    road->wait_time = rand() % MAX_WAIT_TIME;
}

int get_num_cars_on_road(Road *road) {
    return road->num_cars;
}

int get_wait_time_on_road(Road *road) {
    return road->wait_time;
}

void decrement_wait_time(Road *road) {
    road->wait_time--;
}

void print_road_status(Road *road) {
    printf("Cars on road: %d\n", road->num_cars);
    printf("Wait time: %d seconds\n", road->wait_time);
}

int main() {
    srand(time(NULL));

    Road roads[NUM_ROADS];
    for (int i = 0; i < NUM_ROADS; i++) {
        init_road(&roads[i]);
    }

    int cars_added = 0;
    while (cars_added < NUM_CARS) {
        int road_index = rand() % NUM_ROADS;
        if (get_num_cars_on_road(&roads[road_index]) < 10) {
            add_car_to_road(&roads[road_index]);
            cars_added++;
        }
    }

    int total_wait_time = 0;
    for (int i = 0; i < NUM_ROADS; i++) {
        total_wait_time += get_wait_time_on_road(&roads[i]);
    }

    printf("Total wait time: %d seconds\n", total_wait_time);

    return 0;
}