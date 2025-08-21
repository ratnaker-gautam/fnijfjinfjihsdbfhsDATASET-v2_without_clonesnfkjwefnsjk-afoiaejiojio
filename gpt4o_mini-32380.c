//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5
#define SIMULATION_DURATION 30
#define LIGHT_DURATION 5

typedef enum { RED, GREEN } TrafficLight;

typedef struct {
    int position;
    int speed;
} Car;

void initializeCars(Car cars[], int num_cars);
void printRoad(Car cars[], TrafficLight light);
void updateCars(Car cars[], TrafficLight light);
TrafficLight changeTrafficLight(TrafficLight light, int time);
void simulateTraffic();

int main() {
    simulateTraffic();
    return 0;
}

void initializeCars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].position = i * (ROAD_LENGTH / num_cars);
        cars[i].speed = (rand() % 2) + 1;  // speed between 1 and 2
    }
}

void printRoad(Car cars[], TrafficLight light) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = ' ';
    }

    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].position < ROAD_LENGTH)
            road[cars[i].position] = 'C';  // Place car on road
    }
    
    // Traffic light indication
    printf("Traffic light: %s\n", light == RED ? "RED" : "GREEN");
    
    // Print the road
    printf("|%s|\n", road);
}

void updateCars(Car cars[], TrafficLight light) {
    for (int i = 0; i < NUM_CARS; i++) {
        if (light == GREEN) {
            cars[i].position += cars[i].speed;
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position = ROAD_LENGTH;  // Car has exited the road
            }
        }
    }
}

TrafficLight changeTrafficLight(TrafficLight light, int time) {
    if (time % (LIGHT_DURATION * 2) < LIGHT_DURATION) {
        return GREEN;
    } else {
        return RED;
    }
}

void simulateTraffic() {
    TrafficLight light = RED;
    Car cars[NUM_CARS];

    srand(time(NULL)); // Seed for random number generation
    initializeCars(cars, NUM_CARS);

    for (int time = 0; time < SIMULATION_DURATION; time++) {
        light = changeTrafficLight(light, time);
        updateCars(cars, light);
        printRoad(cars, light);
        sleep(1);  // Sleep for 1 second to simulate time passing
    }
}