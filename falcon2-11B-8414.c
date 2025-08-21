//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 1000

// Global variables
int roads[MAX_ROADS];
int cars[MAX_CARS];
int num_cars;
int num_roads;

int get_random_road() {
    return rand() % num_roads;
}

void add_car(int road) {
    cars[num_cars] = road;
    num_cars++;
}

void remove_car(int road) {
    int index = -1;
    for (int i = 0; i < num_cars; i++) {
        if (cars[i] == road) {
            index = i;
            break;
        }
    }
    if (index!= -1) {
        for (int i = index; i < num_cars - 1; i++) {
            cars[i] = cars[i + 1];
        }
        num_cars--;
    }
}

int main() {
    // Initialize global variables
    srand(time(NULL));
    num_roads = MAX_ROADS;
    num_cars = 0;

    // Create roads
    for (int i = 0; i < num_roads; i++) {
        roads[i] = i;
    }

    // Add cars
    for (int i = 0; i < MAX_CARS; i++) {
        int road = get_random_road();
        add_car(road);
    }

    // Simulate traffic flow
    for (int i = 0; i < MAX_CARS; i++) {
        int road = cars[i];
        int next_road = get_random_road();
        if (road!= next_road) {
            remove_car(road);
            add_car(next_road);
        }
    }

    // Print results
    for (int i = 0; i < num_cars; i++) {
        printf("%d ", cars[i]);
    }
    printf("\n");

    return 0;
}