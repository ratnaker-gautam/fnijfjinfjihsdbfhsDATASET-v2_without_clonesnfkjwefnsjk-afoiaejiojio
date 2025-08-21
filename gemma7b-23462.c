//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

// Define traffic light structure
typedef struct TrafficLight {
    int current_state;
    int next_state;
    int timer;
} TrafficLight;

// Define car structure
typedef struct Car {
    int position;
    int direction;
    int speed;
} Car;

TrafficLight traffic_lights[3];
Car cars[MAX_CARS];

void simulate_traffic_flow() {
    // Update traffic light timer
    for (int i = 0; i < 3; i++) {
        traffic_lights[i].timer++;
        if (traffic_lights[i].timer == traffic_lights[i].next_state) {
            traffic_lights[i].current_state = traffic_lights[i].next_state;
        }
    }

    // Move cars
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].position++;
                break;
            case 1:
                cars[i].position--;
                break;
            case 2:
                cars[i].position++;
                break;
            case 3:
                cars[i].position--;
                break;
        }

        // Check if car has reached its destination
        if (cars[i].position == 10) {
            cars[i].direction *= -1;
        } else if (cars[i].position == 0) {
            cars[i].direction *= -1;
        }
    }

    // Print traffic status
    printf("Traffic flow simulation:\n");
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: position %d, direction %d, speed %d\n", i, cars[i].position, cars[i].direction, cars[i].speed);
    }
}

int main() {
    // Initialize traffic lights
    for (int i = 0; i < 3; i++) {
        traffic_lights[i].current_state = 0;
        traffic_lights[i].next_state = 1;
        traffic_lights[i].timer = 0;
    }

    // Initialize cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = 0;
        cars[i].direction = 0;
        cars[i].speed = 2;
    }

    // Simulate traffic flow
    simulate_traffic_flow();

    return 0;
}