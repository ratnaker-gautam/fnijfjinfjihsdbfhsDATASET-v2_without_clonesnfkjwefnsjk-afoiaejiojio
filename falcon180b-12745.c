//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of cars in the simulation
#define NUM_CARS 50
#define NUM_LANES 3
#define NUM_ROADS 10
#define NUM_INTERSECTIONS 5

typedef struct {
    int id;
    int speed;
    int lane;
    int road;
    int intersection;
} Car;

int main() {
    srand(time(NULL));

    // Initialize the cars
    Car cars[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].speed = rand() % 101;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].road = rand() % NUM_ROADS;
        cars[i].intersection = rand() % NUM_INTERSECTIONS;
    }

    // Simulate the traffic flow
    for (int i = 0; i < 1000; i++) {
        printf("Simulation step %d:\n", i);
        for (int j = 0; j < NUM_CARS; j++) {
            int car_speed = cars[j].speed;
            int car_lane = cars[j].lane;
            int car_road = cars[j].road;
            int car_intersection = cars[j].intersection;

            if (car_speed > 0) {
                // Move the car forward
                if (car_lane == 1) {
                    car_road += car_speed;
                } else if (car_lane == 2) {
                    car_road += car_speed * 2;
                } else if (car_lane == 3) {
                    car_road += car_speed * 3;
                } else {
                    // Invalid lane
                    car_road += 0;
                }
            } else {
                // Car is stopped
                car_road += 0;
            }

            // Check if the car has reached an intersection
            if (car_road == car_intersection) {
                // Wait for the intersection to clear
                int intersection_clear = 0;
                while (!intersection_clear) {
                    intersection_clear = 1;
                    for (int k = 0; k < NUM_CARS; k++) {
                        if (k!= j && cars[k].intersection == car_intersection && cars[k].speed > 0) {
                            intersection_clear = 0;
                            break;
                        }
                    }
                }

                // Continue driving after the intersection
                car_speed = rand() % 101;
                car_lane = rand() % NUM_LANES;
                car_road += car_speed;
            }

            // Check if the car has reached the end of the road
            if (car_road >= NUM_ROADS) {
                // Reset the car to the beginning of the road
                car_road = rand() % NUM_ROADS;
            }

            // Print the car's current position
            printf("Car %d is at position %d on road %d\n", j + 1, car_road, car_road);
        }
    }

    return 0;
}