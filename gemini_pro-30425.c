//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of cars
#define MAX_CARS 100

// Define the maximum speed of a car
#define MAX_SPEED 10

// Define the minimum speed of a car
#define MIN_SPEED 1

// Define the probability of a car changing lanes
#define LANE_CHANGE_PROBABILITY 0.1

// Define the length of the road
#define ROAD_LENGTH 1000

// Define the number of lanes
#define NUM_LANES 3

// Define the data structure for a car
typedef struct car {
    int speed;
    int lane;
    int position;
} car;

// Define the data structure for the road
typedef struct road {
    car cars[MAX_CARS];
    int num_cars;
} road;

// Initialize the road
void init_road(road *road) {
    road->num_cars = 0;
    for (int i = 0; i < MAX_CARS; i++) {
        road->cars[i].speed = 0;
        road->cars[i].lane = 0;
        road->cars[i].position = 0;
    }
}

// Add a car to the road
void add_car(road *road) {
    if (road->num_cars < MAX_CARS) {
        road->cars[road->num_cars].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        road->cars[road->num_cars].lane = rand() % NUM_LANES;
        road->cars[road->num_cars].position = 0;
        road->num_cars++;
    }
}

// Update the position of a car
void update_car(road *road, car *car) {
    car->position += car->speed;
    if (car->position > ROAD_LENGTH) {
        car->position -= ROAD_LENGTH;
    }
}

// Check if a car is in front of another car
int is_in_front(car *car1, car *car2) {
    return car1->position > car2->position;
}

// Check if a car is in the same lane as another car
int is_in_same_lane(car *car1, car *car2) {
    return car1->lane == car2->lane;
}

// Check if a car is trying to change lanes
int is_trying_to_change_lanes(car *car) {
    return rand() < LANE_CHANGE_PROBABILITY;
}

// Change the lane of a car
void change_lane(road *road, car *car) {
    int new_lane = rand() % NUM_LANES;
    if (new_lane != car->lane) {
        car->lane = new_lane;
    }
}

// Update the road
void update_road(road *road) {
    for (int i = 0; i < road->num_cars; i++) {
        update_car(road, &road->cars[i]);
        if (is_trying_to_change_lanes(&road->cars[i])) {
            change_lane(road, &road->cars[i]);
        }
        for (int j = i + 1; j < road->num_cars; j++) {
            if (is_in_same_lane(&road->cars[i], &road->cars[j]) && is_in_front(&road->cars[i], &road->cars[j])) {
                road->cars[i].speed = road->cars[j].speed - 1;
                if (road->cars[i].speed < MIN_SPEED) {
                    road->cars[i].speed = MIN_SPEED;
                }
            }
        }
    }
}

// Print the road
void print_road(road *road) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        for (int j = 0; j < NUM_LANES; j++) {
            for (int k = 0; k < road->num_cars; k++) {
                if (road->cars[k].lane == j && road->cars[k].position == i) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL));
    road road;
    init_road(&road);
    for (int i = 0; i < 1000; i++) {
        add_car(&road);
        update_road(&road);
        print_road(&road);
    }
    return 0;
}