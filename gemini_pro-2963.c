//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <time.h>
#include <math.h>

#define NUM_LANES 4
#define NUM_ROAD_SEGMENTS 20
#define MAX_CARS_PER_SEGMENT 5
#define CAR_LENGTH 5
#define TIME_STEP 0.1

struct car {
    float position;
    float velocity;
    float acceleration;
    int lane;
};

struct road_segment {
    struct car cars[MAX_CARS_PER_SEGMENT];
    int num_cars;
};

struct traffic_flow {
    struct road_segment road_segments[NUM_ROAD_SEGMENTS];
};

void initialize_traffic_flow(struct traffic_flow *tf) {
    for (int i = 0; i < NUM_ROAD_SEGMENTS; i++) {
        tf->road_segments[i].num_cars = 0;
    }
}

void add_car_to_traffic_flow(struct traffic_flow *tf, struct car *car) {
    for (int i = 0; i < NUM_ROAD_SEGMENTS; i++) {
        if (tf->road_segments[i].num_cars < MAX_CARS_PER_SEGMENT) {
            tf->road_segments[i].cars[tf->road_segments[i].num_cars++] = *car;
            break;
        }
    }
}

void update_traffic_flow(struct traffic_flow *tf) {
    for (int i = 0; i < NUM_ROAD_SEGMENTS; i++) {
        for (int j = 0; j < tf->road_segments[i].num_cars; j++) {
            struct car *car = &tf->road_segments[i].cars[j];

            // Update car's position
            car->position += car->velocity * TIME_STEP;

            // Update car's velocity
            car->velocity += car->acceleration * TIME_STEP;

            // Update car's acceleration
            car->acceleration = 0;

            // Check if car has reached the end of the road
            if (car->position >= NUM_ROAD_SEGMENTS * CAR_LENGTH) {
                // Remove car from traffic flow
                for (int k = j; k < tf->road_segments[i].num_cars - 1; k++) {
                    tf->road_segments[i].cars[k] = tf->road_segments[i].cars[k + 1];
                }
                tf->road_segments[i].num_cars--;
            }
        }
    }
}

void draw_traffic_flow(struct traffic_flow *tf) {
    for (int i = 0; i < NUM_ROAD_SEGMENTS; i++) {
        for (int j = 0; j < tf->road_segments[i].num_cars; j++) {
            struct car *car = &tf->road_segments[i].cars[j];

            // Draw car
            for (int k = 0; k < CAR_LENGTH; k++) {
                printf("=");
            }
        }

        printf("\n");
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create traffic flow
    struct traffic_flow tf;
    initialize_traffic_flow(&tf);

    // Add cars to traffic flow
    for (int i = 0; i < 10; i++) {
        struct car car;
        car.position = 0;
        car.velocity = rand() % 10;
        car.acceleration = 0;
        car.lane = rand() % NUM_LANES;
        add_car_to_traffic_flow(&tf, &car);
    }

    // Update traffic flow
    for (int i = 0; i < 100; i++) {
        update_traffic_flow(&tf);
        draw_traffic_flow(&tf);
        printf("\n");
    }

    return 0;
}