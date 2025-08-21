//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 20
#define MAX_CARS 5
#define ROAD_EMPTY "🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗🚗"
#define CARS_SPACE "☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️☀️"

typedef struct {
    unsigned int carCount;
    char road[ROAD_LENGTH + 1];
} Traffic;

void initTraffic(Traffic *traffic) {
    traffic->carCount = 0;
    for (int i = 0; i < ROAD_LENGTH; i++) {
        traffic->road[i] = ' ';
    }
    traffic->road[ROAD_LENGTH] = '\0';
}

void displayRoad(const Traffic *traffic) {
    printf("\nCurrent Traffic Flow: %s\n", traffic->road);
    printf("Total Cars: %u\n", traffic->carCount);
}

void addCar(Traffic *traffic) {
    if (traffic->carCount < MAX_CARS) {
        for (int i = 0; i < ROAD_LENGTH; i++) {
            if (traffic->road[i] == ' ') {
                traffic->road[i] = '🚗';
                traffic->carCount++;
                break;
            }
        }
    } else {
        printf("🚦 The road is full! No more cars can enter. 🛑\n");
    }
}

void removeCar(Traffic *traffic) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        if (traffic->road[i] == '🚗') {
            traffic->road[i] = ' ';
            traffic->carCount--;
            break;
        }
    }
}

void simulateTraffic(Traffic *traffic) {
    srand(time(NULL));

    for (int step = 0; step < 20; step++) {
        printf("\n--- Step %d ---\n", step + 1);
        
        if (rand() % 2 == 0) {
            addCar(traffic);
        } else {
            removeCar(traffic);
        }

        displayRoad(traffic);
        sleep(1); // Sleep for 1 second to simulate time passing
    }
}

int main() {
    Traffic traffic;
    initTraffic(&traffic);
    printf("🌞 Welcome to the Happy Traffic Flow Simulation! 🌞\n");
    printf("Let's see how many cars can travel on our sunny road! 🚗☀️\n");

    simulateTraffic(&traffic);
    printf("🚗✨ Thank you for joining our simulation! Drive safely! 🚗✨\n");

    return 0;
}