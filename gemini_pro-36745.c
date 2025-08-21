//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 3
#define NUM_CARS 100
#define MAX_SPEED 10

struct car {
    int lane;
    int speed;
    int next_speed;
};

void print_traffic(struct car *cars) {
    for (int i = 0; i < NUM_LANES; i++) {
        for (int j = 0; j < NUM_CARS; j++) {
            if (cars[j].lane == i) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create cars
    struct car cars[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].next_speed = cars[i].speed;
    }

    // Simulate traffic
    int time = 0;
    while (time < 100) {
        // Update car speeds
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].speed = cars[i].next_speed;
        }

        // Calculate next car speeds
        for (int i = 0; i < NUM_CARS; i++) {
            // Car in front
            int car_in_front = -1;
            for (int j = i - 1; j >= 0; j--) {
                if (cars[j].lane == cars[i].lane && cars[j].speed <= cars[i].speed) {
                    car_in_front = j;
                    break;
                }
            }

            // Car behind
            int car_behind = -1;
            for (int j = i + 1; j < NUM_CARS; j++) {
                if (cars[j].lane == cars[i].lane && cars[j].speed >= cars[i].speed) {
                    car_behind = j;
                    break;
                }
            }

            // Update next speed
            if (car_in_front != -1) {
                cars[i].next_speed = cars[car_in_front].speed - 1;
            } else if (car_behind != -1) {
                cars[i].next_speed = cars[car_behind].speed + 1;
            } else {
                cars[i].next_speed = cars[i].speed;
            }

            // Ensure speed is within bounds
            if (cars[i].next_speed < 0) {
                cars[i].next_speed = 0;
            } else if (cars[i].next_speed > MAX_SPEED) {
                cars[i].next_speed = MAX_SPEED;
            }
        }

        // Move cars
        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i].speed > 0) {
                cars[i].lane -= cars[i].speed;
                if (cars[i].lane < 0) {
                    cars[i].lane += NUM_LANES;
                }
            }
        }

        // Print traffic
        print_traffic(cars);

        // Increment time
        time++;
    }

    return 0;
}