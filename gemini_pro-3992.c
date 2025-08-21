//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_SPEED 100

typedef struct {
    int id;
    int speed;
    int position;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];

void initialize_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].speed = rand() % MAX_SPEED;
        vehicles[i].position = rand() % 1000;
    }
}

void update_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].position += vehicles[i].speed;

        if (vehicles[i].position >= 1000) {
            vehicles[i].position = 0;
        }
    }
}

void display_vehicles() {
    printf("\n\n");
    for (int i = 0; i < MAX_VEHICLES; i++) {
        printf("Vehicle %d: Speed = %d, Position = %d\n", vehicles[i].id, vehicles[i].speed, vehicles[i].position);
    }
}

int main() {
    srand(time(NULL));

    initialize_vehicles();

    for (int i = 0; i < 100; i++) {
        update_vehicles();
        display_vehicles();
    }

    return 0;
}