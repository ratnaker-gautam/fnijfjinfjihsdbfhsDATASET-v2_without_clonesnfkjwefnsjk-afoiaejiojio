//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h> // For sleep function

#define ROAD_LENGTH 100
#define NUM_VEHICLES 10
#define MAX_SPEED 3
#define EMPTY ' '
#define CAR 'C'

typedef struct {
    int position;
    int speed;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];

void initialize_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].position = rand() % (ROAD_LENGTH - 5);
        vehicles[i].speed = 1 + rand() % MAX_SPEED;
    }
}

void display_road() {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY;
    }
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < NUM_VEHICLES; i++) {
        if (vehicles[i].position < ROAD_LENGTH) {
            road[vehicles[i].position] = CAR;
        }
    }
    
    printf("\r%s", road);
    fflush(stdout);
}

void update_positions() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].position += vehicles[i].speed;
        if (vehicles[i].position >= ROAD_LENGTH) {
            vehicles[i].position = ROAD_LENGTH - 1; 
            vehicles[i].speed = 0; // Stop vehicle if it reaches the end
        }
    }
}

void handle_collisions() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        for (int j = i + 1; j < NUM_VEHICLES; j++) {
            if (vehicles[i].position == vehicles[j].position) {
                printf("\nCollision detected between vehicle %d and %d at position %d!\n",
                       i + 1, j + 1, vehicles[i].position);
                vehicles[i].speed = vehicles[j].speed = 0; // Stop both vehicles
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initialize_vehicles();
    
    while (1) {
        display_road();
        update_positions();
        handle_collisions();
        
        usleep(200000); // Delay for 200 milliseconds
    }
    return 0;
}