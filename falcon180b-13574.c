//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 3
#define YELLOW_LIGHT_DURATION 2
#define GREEN_LIGHT_DURATION 5

#define NUM_ROADS 4

enum road_state {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
};

void initialize_road_state(enum road_state *road_state) {
    *road_state = RED_LIGHT;
}

void change_road_state(enum road_state *road_state) {
    switch (*road_state) {
        case RED_LIGHT:
            *road_state = YELLOW_LIGHT;
            break;
        case YELLOW_LIGHT:
            *road_state = GREEN_LIGHT;
            break;
        case GREEN_LIGHT:
            *road_state = RED_LIGHT;
            break;
    }
}

void print_road_state(enum road_state road_state) {
    switch (road_state) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
    }
}

void run_traffic_light(int road_index, int duration_seconds) {
    enum road_state road_state = RED_LIGHT;
    time_t start_time = time(NULL);
    time_t current_time = start_time;
    while (difftime(current_time, start_time) < duration_seconds) {
        print_road_state(road_state);
        current_time = time(NULL);
        change_road_state(&road_state);
    }
}

int main() {
    srand(time(NULL));
    int road_indices[NUM_ROADS] = {0, 1, 2, 3};
    for (int i = 0; i < NUM_ROADS; ++i) {
        int road_index = rand() % NUM_ROADS;
        int duration_seconds = rand() % 10 + 1;
        printf("Traffic light on road %d will run for %d seconds\n", road_index, duration_seconds);
        run_traffic_light(road_index, duration_seconds);
        printf("\n");
    }
    return 0;
}