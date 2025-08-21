//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define NUM_LANES 3
#define ROAD_LENGTH 1000

// Car struct
typedef struct car {
    int lane;
    int position;
    int speed;
} car;

// Road struct
typedef struct road {
    car cars[NUM_CARS];
} road;

// Initialize the road
void init_road(road *r) {
    for (int i = 0; i < NUM_CARS; i++) {
        r->cars[i].lane = rand() % NUM_LANES;
        r->cars[i].position = rand() % ROAD_LENGTH;
        r->cars[i].speed = rand() % 20 + 1;
    }
}

// Update the road
void update_road(road *r) {
    for (int i = 0; i < NUM_CARS; i++) {
        // Update the car's position
        r->cars[i].position += r->cars[i].speed;

        // Wrap around the road if necessary
        if (r->cars[i].position >= ROAD_LENGTH) {
            r->cars[i].position -= ROAD_LENGTH;
        }

        // Check for collisions
        for (int j = i + 1; j < NUM_CARS; j++) {
            if (r->cars[i].lane == r->cars[j].lane && r->cars[i].position == r->cars[j].position) {
                // Collision!
                r->cars[i].speed = 0;
                r->cars[j].speed = 0;
            }
        }
    }
}

// Print the road
void print_road(road *r) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        for (int j = 0; j < NUM_LANES; j++) {
            int car_count = 0;
            for (int k = 0; k < NUM_CARS; k++) {
                if (r->cars[k].lane == j && r->cars[k].position == i) {
                    car_count++;
                }
            }
            if (car_count > 0) {
                printf("%d", car_count);
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the road
    road r;
    init_road(&r);

    // Update the road
    for (int i = 0; i < 1000; i++) {
        update_road(&r);
    }

    // Print the road
    print_road(&r);

    return 0;
}