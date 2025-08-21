//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_CARS 100
#define MAX_TIME_STEPS 1000

typedef struct {
    int id;
    double x;
    double y;
    double speed;
    double direction;
    int lane;
    int status;
} Car;

int main() {
    srand(time(NULL)); // Seed random number generator

    Car cars[MAX_NUM_CARS]; // Array of cars
    int num_cars = 0; // Number of cars

    for (int i = 0; i < MAX_NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].x = rand() % 100 - 50; // Random x-coordinate between -50 and 50
        cars[i].y = rand() % 100 - 50; // Random y-coordinate between -50 and 50
        cars[i].speed = 5.0 + (rand() % 10) - 5; // Random speed between 5 and 10
        cars[i].direction = rand() % 4; // Random direction (0: north, 1: east, 2: south, 3: west)
        cars[i].lane = rand() % 4; // Random lane (0: left, 1: middle, 2: right)
        cars[i].status = 1; // All cars start in the "moving" status

        if (num_cars == 0) {
            printf("Car %d is moving from (%d, %d) to (%d, %d) with speed %f and direction %d\n", i, cars[i].x, cars[i].y, cars[i].x + cars[i].speed * cars[i].direction, cars[i].y + cars[i].speed * cars[i].direction, cars[i].speed, cars[i].direction);
        } else {
            printf("Car %d is moving from (%d, %d) to (%d, %d) with speed %f and direction %d\n", i, cars[i].x, cars[i].y, cars[i].x + cars[i].speed * cars[i].direction, cars[i].y + cars[i].speed * cars[i].direction, cars[i].speed, cars[i].direction);
        }

        num_cars++;
    }

    printf("Initial positions of cars:\n");
    for (int i = 0; i < MAX_NUM_CARS; i++) {
        printf("Car %d: (%d, %d)\n", i, cars[i].x, cars[i].y);
    }

    // Traffic flow simulation loop
    for (int time_step = 0; time_step < MAX_TIME_STEPS; time_step++) {
        int num_moving_cars = 0; // Number of cars in the "moving" status
        int num_stopped_cars = 0; // Number of cars in the "stopped" status

        for (int i = 0; i < num_cars; i++) {
            if (cars[i].status == 1) {
                int next_x = cars[i].x + cars[i].speed * cars[i].direction;
                int next_y = cars[i].y + cars[i].speed * cars[i].direction;

                if (next_x < 0 || next_x >= 100 || next_y < 0 || next_y >= 100) {
                    cars[i].status = 0; // Car has reached the end of the road
                    num_stopped_cars++;
                } else {
                    cars[i].x = next_x;
                    cars[i].y = next_y;
                    num_moving_cars++;
                }
            } else if (cars[i].status == 0) {
                int next_x = cars[i].x + cars[i].speed * cars[i].direction;
                int next_y = cars[i].y + cars[i].speed * cars[i].direction;

                if (next_x >= 0 && next_x < 100 && next_y >= 0 && next_y < 100) {
                    cars[i].status = 1; // Car has entered the road
                    num_moving_cars++;
                }
            }
        }

        printf("Time step %d:\n", time_step + 1);
        printf("- %d moving cars\n", num_moving_cars);
        printf("- %d stopped cars\n", num_stopped_cars);
    }

    return 0;
}