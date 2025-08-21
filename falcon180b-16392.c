//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 100
#define MAX_TIME 1000

//Define the structure of a road
typedef struct {
    int length;
    int speed_limit;
    int num_cars;
} Road;

//Define the structure of a car
typedef struct {
    int speed;
    int position;
    int destination;
} Car;

//Initialize the roads
Road roads[MAX_ROADS];

//Initialize the cars
Car cars[MAX_CARS];

//Function to initialize the roads
void init_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 1000 + 1;
        roads[i].speed_limit = rand() % 50 + 1;
        roads[i].num_cars = 0;
    }
}

//Function to initialize the cars
void init_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].speed = rand() % 50 + 1;
        cars[i].position = 0;
        cars[i].destination = rand() % MAX_ROADS;
    }
}

//Function to update the position of a car
void update_position(int car_id) {
    int road_id = cars[car_id].destination;
    int speed = cars[car_id].speed;
    int position = cars[car_id].position;
    int length = roads[road_id].length;

    if (position + speed <= length) {
        cars[car_id].position += speed;
    } else {
        cars[car_id].position = length;
        arrive_car(car_id);
    }
}

//Function to handle the arrival of a car at its destination
void arrive_car(int car_id) {
    int road_id = cars[car_id].destination;
    int position = cars[car_id].position;

    if (position == 0) {
        printf("Car %d has arrived at road %d\n", car_id, road_id);
    } else {
        printf("Car %d is waiting at road %d\n", car_id, road_id);
    }

    cars[car_id].destination = -1;
    roads[road_id].num_cars--;
}

//Function to simulate the traffic flow for a given time
void simulate_traffic(int time) {
    int i, j;
    for (i = 0; i < time; i++) {
        for (j = 0; j < MAX_CARS; j++) {
            if (cars[j].destination!= -1) {
                update_position(j);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_roads();
    init_cars();
    simulate_traffic(MAX_TIME);

    return 0;
}