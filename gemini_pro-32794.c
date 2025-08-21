//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 100
#define MAX_ROAD_LENGTH 1000
#define MAX_SPEED 100

typedef struct car {
    int id;
    int position;
    int speed;
    int destination;
} car;

typedef struct road {
    int length;
    int num_cars;
    car cars[MAX_CARS];
} road;

void print_road(road *road) {
    for (int i = 0; i < road->length; i++) {
        if (road->cars[i].id != 0) {
            printf("Car %d at position %d\n", road->cars[i].id, road->cars[i].position);
        }
    }
}

void update_road(road *road) {
    for (int i = 0; i < road->num_cars; i++) {
        // Update the car's position
        road->cars[i].position += road->cars[i].speed;

        // Check if the car has reached its destination
        if (road->cars[i].position >= road->cars[i].destination) {
            // Remove the car from the road
            road->cars[i] = road->cars[road->num_cars - 1];
            road->num_cars--;
        }
    }
}

int main() {
    // Create a road
    road road;
    road.length = MAX_ROAD_LENGTH;
    road.num_cars = 0;

    // Add some cars to the road
    for (int i = 0; i < MAX_CARS; i++) {
        car car;
        car.id = i;
        car.position = rand() % road.length;
        car.speed = rand() % MAX_SPEED;
        car.destination = rand() % road.length;
        road.cars[road.num_cars] = car;
        road.num_cars++;
    }

    // Print the initial state of the road
    print_road(&road);

    // Update the road until all cars have reached their destinations
    while (road.num_cars > 0) {
        update_road(&road);
        print_road(&road);
    }

    return 0;
}