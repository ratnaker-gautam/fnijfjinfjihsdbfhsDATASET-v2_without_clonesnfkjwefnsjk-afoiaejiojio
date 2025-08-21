//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 2
#define NUM_CARS 50
#define MAX_SPEED 20
#define MIN_SPEED 5

// Define road struct
typedef struct {
    int num_cars;
    int avg_speed;
} Road;

// Initialize road structs
Road roads[NUM_ROADS] = {
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0}
};

// Function to print road information
void print_road(int road_num) {
    printf("Road %d: %d cars, avg speed %.2f\n", road_num, roads[road_num].num_cars, roads[road_num].avg_speed);
}

// Function to update road information
void update_road(int road_num, int num_cars, int avg_speed) {
    roads[road_num].num_cars = num_cars;
    roads[road_num].avg_speed = avg_speed;
}

// Function to simulate car movement
void simulate_car_movement(int road_num, int car_num, int speed) {
    int lane = rand() % NUM_LANES;
    int distance = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    int time = distance / speed;

    printf("Car %d on road %d, lane %d moving at %.2f mph for %d seconds\n", car_num, road_num, lane, speed, time);

    update_road(road_num, roads[road_num].num_cars + 1, (roads[road_num].avg_speed * roads[road_num].num_cars + speed) / (roads[road_num].num_cars + 1));
}

// Main function
int main() {
    srand(time(NULL));

    int road_num, car_num;
    for (road_num = 0; road_num < NUM_ROADS; road_num++) {
        for (car_num = 0; car_num < NUM_CARS; car_num++) {
            int speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
            simulate_car_movement(road_num, car_num, speed);
        }
    }

    for (road_num = 0; road_num < NUM_ROADS; road_num++) {
        print_road(road_num);
    }

    return 0;
}