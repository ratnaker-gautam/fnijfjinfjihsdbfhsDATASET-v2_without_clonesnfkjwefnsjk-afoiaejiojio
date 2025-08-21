//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_ROAD_LENGTH 1000

typedef struct {
    int id;
    int speed;
    int position;
    bool is_stopped;
} vehicle_t;

typedef struct {
    int length;
    int num_vehicles;
    vehicle_t vehicles[MAX_VEHICLES];
} road_t;

road_t road;

void initialize_road() {
    road.length = MAX_ROAD_LENGTH;
    road.num_vehicles = 0;

    for (int i = 0; i < MAX_VEHICLES; i++) {
        road.vehicles[i].id = i;
        road.vehicles[i].speed = rand() % 10 + 1;
        road.vehicles[i].position = rand() % MAX_ROAD_LENGTH;
        road.vehicles[i].is_stopped = false;
    }
}

void print_road() {
    for (int i = 0; i < road.num_vehicles; i++) {
        for (int j = 0; j < road.vehicles[i].position; j++) {
            printf(" ");
        }
        printf("V%d", road.vehicles[i].id);
    }
    printf("\n");
}

void update_vehicles() {
    for (int i = 0; i < road.num_vehicles; i++) {
        if (road.vehicles[i].is_stopped) {
            continue;
        }

        int next_position = road.vehicles[i].position + road.vehicles[i].speed;

        if (next_position >= road.length) {
            next_position = 0;
        }

        for (int j = 0; j < road.num_vehicles; j++) {
            if (i == j) {
                continue;
            }

            if (road.vehicles[j].position == next_position) {
                road.vehicles[i].is_stopped = true;
                break;
            }
        }

        if (!road.vehicles[i].is_stopped) {
            road.vehicles[i].position = next_position;
        }
    }
}

int main() {
    srand(time(NULL));

    initialize_road();

    while (true) {
        update_vehicles();
        print_road();

        sleep(1);
    }

    return 0;
}