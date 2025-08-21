//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 20
#define MAX_DELAY 1000

// Define structure for a road
typedef struct {
    int num_cars;
    int delay;
} Road;

// Function to initialize roads
void init_roads(Road roads[NUM_ROADS]) {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i].num_cars = 0;
        roads[i].delay = 0;
    }
}

// Function to add a car to a road
void add_car(Road *road) {
    road->num_cars++;
    road->delay = rand() % MAX_DELAY;
}

// Function to move cars along a road
void move_cars(Road roads[NUM_ROADS]) {
    for (int i = 0; i < NUM_ROADS; i++) {
        if (roads[i].num_cars > 0) {
            for (int j = 0; j < roads[i].num_cars; j++) {
                printf("Car on road %d is moving...\n", i);
                roads[i].delay--;
                if (roads[i].delay <= 0) {
                    printf("Car on road %d has reached its destination.\n", i);
                    roads[i].num_cars--;
                    roads[i].delay = rand() % MAX_DELAY;
                }
            }
        }
    }
}

// Function to print current status of roads
void print_roads(Road roads[NUM_ROADS]) {
    for (int i = 0; i < NUM_ROADS; i++) {
        printf("Road %d has %d cars and a delay of %d ms.\n", i, roads[i].num_cars, roads[i].delay);
    }
}

int main() {
    srand(time(NULL));

    // Initialize roads
    Road roads[NUM_ROADS];
    init_roads(roads);

    // Add cars to roads
    for (int i = 0; i < NUM_ROADS; i++) {
        for (int j = 0; j < NUM_CARS; j++) {
            add_car(&roads[i]);
        }
    }

    // Print initial status of roads
    printf("Initial status of roads:\n");
    print_roads(roads);

    // Move cars along roads
    for (int i = 0; i < 10; i++) {
        move_cars(roads);
        printf("\nStatus of roads after %d seconds:\n", i);
        print_roads(roads);
    }

    return 0;
}