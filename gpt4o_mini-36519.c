//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 10
#define GREEN_TIME 5
#define RED_TIME 3

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

typedef struct {
    int id;
    int position;
    int speed;
} Vehicle;

typedef struct {
    TrafficLightState state;
    int timer;
} TrafficLight;

void initializeVehicles(Vehicle vehicles[], int count) {
    for (int i = 0; i < count; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].position = 0;
        vehicles[i].speed = rand() % 3 + 1; // Speed between 1 and 3
    }
}

void initializeTrafficLight(TrafficLight *light) {
    light->state = GREEN;
    light->timer = GREEN_TIME;
}

void updateTrafficLight(TrafficLight *light) {
    if (light->timer > 0) {
        light->timer--;
    } else {
        if (light->state == GREEN) {
            light->state = YELLOW;
            light->timer = 1;
        } else if (light->state == YELLOW) {
            light->state = RED;
            light->timer = RED_TIME;
        } else {
            light->state = GREEN;
            light->timer = GREEN_TIME;
        }
    }
}

void updateVehicles(Vehicle vehicles[], int count, TrafficLight *light) {
    for (int i = 0; i < count; i++) {
        if (light->state == GREEN || (light->state == YELLOW && vehicles[i].position < 10)) {
            vehicles[i].position += vehicles[i].speed;
            if (vehicles[i].position > 30) {
                vehicles[i].position = 30; // Limit vehicle to the endpoint
            }
        }
    }
}

void displayStatus(Vehicle vehicles[], int count, TrafficLight *light) {
    printf("\nTraffic Light: %s | Timer: %d\n", 
           light->state == RED ? "RED" : light->state == GREEN ? "GREEN" : "YELLOW", 
           light->timer);
    for (int i = 0; i < count; i++) {
        printf("Vehicle %d - Position: %d, Speed: %d\n", 
               vehicles[i].id, vehicles[i].position, vehicles[i].speed);
    }
    printf("------------------------------------------------------------\n");
}

int main() {
    srand(time(NULL));
    Vehicle vehicles[MAX_VEHICLES];
    TrafficLight trafficLight;

    initializeVehicles(vehicles, MAX_VEHICLES);
    initializeTrafficLight(&trafficLight);

    for (int i = 0; i < 50; i++) {
        updateTrafficLight(&trafficLight);
        updateVehicles(vehicles, MAX_VEHICLES, &trafficLight);
        displayStatus(vehicles, MAX_VEHICLES, &trafficLight);
        sleep(1);
    }

    return 0;
}