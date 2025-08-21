//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000

// Car data structure
typedef struct {
    int position;
    int speed;
} Car;

// Road data structure
typedef struct {
    Car cars[NUM_CARS];
} Road;

// Initialize the road
void init_road(Road *road) {
    for (int i = 0; i < NUM_CARS; i++) {
        road->cars[i].position = rand() % ROAD_LENGTH;
        road->cars[i].speed = rand() % 10 + 1;
    }
}

// Update the road
void update_road(Road *road) {
    for (int i = 0; i < NUM_CARS; i++) {
        road->cars[i].position += road->cars[i].speed;

        // Wrap around if the car reaches the end of the road
        if (road->cars[i].position >= ROAD_LENGTH) {
            road->cars[i].position -= ROAD_LENGTH;
        }
    }
}

// Draw the road
void draw_road(Road *road) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        int num_cars = 0;
        for (int j = 0; j < NUM_CARS; j++) {
            if (road->cars[j].position == i) {
                num_cars++;
            }
        }

        if (num_cars > 0) {
            printf("%d ", num_cars);
        } else {
            printf("  ");
        }
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the road
    Road road;
    init_road(&road);

    // Update the road
    for (int i = 0; i < 100; i++) {
        update_road(&road);
        draw_road(&road);
    }

    return 0;
}