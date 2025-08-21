//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROADS 100
#define MAX_CARS 1000

// Struct for a road
typedef struct {
    int length;
    int speed_limit;
    int num_lanes;
    int traffic_density;
} Road;

// Struct for a car
typedef struct {
    int position;
    int speed;
    int destination;
} Car;

// Function to initialize roads
void initialize_roads(Road roads[], int num_roads) {
    for (int i = 0; i < num_roads; i++) {
        roads[i].length = rand() % 1000 + 1;
        roads[i].speed_limit = rand() % 50 + 1;
        roads[i].num_lanes = rand() % 4 + 1;
        roads[i].traffic_density = rand() % 10;
    }
}

// Function to initialize cars
void initialize_cars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].position = 0;
        cars[i].speed = rand() % 50 + 1;
        cars[i].destination = rand() % 1000;
    }
}

// Function to simulate traffic flow
void traffic_simulation(Road roads[], Car cars[], int num_roads, int num_cars) {
    int current_time = 0;
    while (current_time < 1000) {
        for (int i = 0; i < num_cars; i++) {
            int road_index = cars[i].position / roads[cars[i].position % MAX_ROADS].length;
            int road_progress = cars[i].position % roads[road_index].length;
            int speed = roads[road_index].speed_limit;
            if (roads[road_index].traffic_density > 0) {
                speed -= (roads[road_index].traffic_density - 1) * 5;
            }
            cars[i].position += speed;
            if (cars[i].position >= cars[i].destination) {
                cars[i].position = 0;
                cars[i].destination = rand() % 1000;
            }
        }
        current_time++;
    }
}

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    initialize_roads(roads, 10);

    Car cars[MAX_CARS];
    initialize_cars(cars, 100);

    traffic_simulation(roads, cars, 10, 100);

    return 0;
}