//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_CARS 100
#define MAX_TRAFFIC_LIGHTS 5

struct TrafficLight {
    int duration;
    bool isGreen;
};

struct Car {
    int id;
    int destination;
    int speed;
    int currentLane;
    int currentDirection;
    int nextLane;
    int nextDirection;
};

void initializeTrafficLights(struct TrafficLight lights[MAX_TRAFFIC_LIGHTS]) {
    for (int i = 0; i < MAX_TRAFFIC_LIGHTS; i++) {
        lights[i].duration = rand() % 10 + 5;
        lights[i].isGreen = true;
    }
}

void initializeCars(struct Car cars[MAX_CARS]) {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].destination = rand() % MAX_TRAFFIC_LIGHTS;
        cars[i].speed = rand() % 5 + 1;
        cars[i].currentLane = rand() % 3;
        cars[i].currentDirection = rand() % 2;
        cars[i].nextLane = rand() % 3;
        cars[i].nextDirection = rand() % 2;
    }
}

void printCars(struct Car cars[MAX_CARS]) {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: Destination = %d, Speed = %d, Current Lane = %d, Current Direction = %d, Next Lane = %d, Next Direction = %d\n",
               cars[i].id, cars[i].destination, cars[i].speed, cars[i].currentLane, cars[i].currentDirection, cars[i].nextLane, cars[i].nextDirection);
    }
}

void printTrafficLights(struct TrafficLight lights[MAX_TRAFFIC_LIGHTS]) {
    for (int i = 0; i < MAX_TRAFFIC_LIGHTS; i++) {
        printf("Traffic Light %d: Duration = %d, Is Green = %s\n", i + 1, lights[i].duration, lights[i].isGreen ? "true" : "false");
    }
}

void simulateTraffic(struct TrafficLight lights[MAX_TRAFFIC_LIGHTS], struct Car cars[MAX_CARS]) {
    while (true) {
        // Update traffic lights
        for (int i = 0; i < MAX_TRAFFIC_LIGHTS; i++) {
            lights[i].duration--;
            if (lights[i].duration == 0) {
                lights[i].isGreen = !lights[i].isGreen;
                lights[i].duration = rand() % 10 + 5;
            }
        }

        // Update cars
        for (int i = 0; i < MAX_CARS; i++) {
            if (lights[cars[i].currentLane].isGreen && cars[i].currentDirection == 0) {
                cars[i].currentLane++;
            } else if (lights[cars[i].currentLane].isGreen && cars[i].currentDirection == 1) {
                cars[i].currentLane--;
            }

            if (cars[i].currentLane == cars[i].destination) {
                printf("Car %d reached destination.\n", cars[i].id);
                cars[i].currentLane = 0;
                cars[i].currentDirection = 0;
                cars[i].destination = rand() % MAX_TRAFFIC_LIGHTS;
            }
        }

        printCars(cars);
        printTrafficLights(lights);
        printf("\n");
        sleep(1);
    }
}

int main() {
    srand(time(NULL));

    struct TrafficLight lights[MAX_TRAFFIC_LIGHTS];
    initializeTrafficLights(lights);

    struct Car cars[MAX_CARS];
    initializeCars(cars);

    simulateTraffic(lights, cars);

    return 0;
}