//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: interoperable
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define MAX_VEICLES 10
#define MAX_LANE 3

typedef struct Vehicle {
    int lane;
    int position;
    int speed;
    int direction;
} Vehicle;

Vehicle vehicles[MAX_VEICLES];

void initializeVehicles() {
    for (int i = 0; i < MAX_VEICLES; i++) {
        vehicles[i].lane = 1;
        vehicles[i].position = 0;
        vehicles[i].speed = 2;
        vehicles[i].direction = 1;
    }
}

void updateVehicles() {
    for (int i = 0; i < MAX_VEICLES; i++) {
        vehicles[i].position += vehicles[i].speed * vehicles[i].direction * 0.1;
        if (vehicles[i].position > MAX_LANE - 1) {
            vehicles[i].direction = -1;
        } else if (vehicles[i].position < 0) {
            vehicles[i].direction = 1;
        }
    }
}

void drawVehicles() {
    for (int i = 0; i < MAX_VEICLES; i++) {
        switch (vehicles[i].lane) {
            case 0:
                printf("o ");
                break;
            case 1:
                printf("O ");
                break;
            case 2:
                printf("o ");
                break;
        }
    }
    printf("\n");
}

int main() {
    initializeVehicles();
    for (int i = 0; i < 100; i++) {
        updateVehicles();
        drawVehicles();
    }
    return 0;
}