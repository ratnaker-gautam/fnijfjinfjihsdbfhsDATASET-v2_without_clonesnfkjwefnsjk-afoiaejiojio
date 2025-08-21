//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MAX_TIME 600

enum {
    RED = 0,
    YELLOW = 1,
    GREEN = 2
};

struct road {
    int cars[MAX_TIME];
    int lights[MAX_TIME];
    int current_light;
    int current_time;
};

void init_road(struct road *road) {
    for (int i = 0; i < MAX_TIME; i++) {
        road->cars[i] = 0;
        road->lights[i] = RED;
    }
    road->current_light = RED;
    road->current_time = 0;
}

void add_car(struct road *road, int time) {
    road->cars[time]++;
}

void change_light(struct road *road) {
    road->current_light = (road->current_light + 1) % 3;
    road->current_time++;
}

int main() {
    srand(time(NULL));

    struct road roads[MAX_ROADS];
    for (int i = 0; i < MAX_ROADS; i++) {
        init_road(&roads[i]);
    }

    int num_roads = 5;
    int num_cars = 50;

    for (int i = 0; i < num_roads; i++) {
        for (int j = 0; j < num_cars; j++) {
            int road_index = rand() % num_roads;
            int time = rand() % MAX_TIME;
            add_car(&roads[road_index], time);
        }
    }

    int current_time = 0;
    while (current_time < MAX_TIME) {
        for (int i = 0; i < num_roads; i++) {
            change_light(&roads[i]);
        }
        current_time++;
    }

    for (int i = 0; i < num_roads; i++) {
        printf("Road %d:\n", i);
        for (int j = 0; j < MAX_TIME; j++) {
            if (roads[i].lights[j] == RED) {
                printf("  X");
            } else if (roads[i].lights[j] == YELLOW) {
                printf("  Y");
            } else {
                printf("  G");
            }
        }
        printf("\n");
    }

    return 0;
}