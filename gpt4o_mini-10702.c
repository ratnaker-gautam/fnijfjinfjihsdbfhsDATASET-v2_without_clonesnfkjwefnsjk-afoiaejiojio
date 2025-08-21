//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 5
#define MOVE_DISTANCE 10

typedef enum { FORWARD, BACKWARD, LEFT, RIGHT } Direction;

typedef struct {
    int id;
    int x, y;
    Direction dir;
} Vehicle;

void initVehicle(Vehicle *v, int id) {
    v->id = id;
    v->x = rand() % 100;
    v->y = rand() % 100;
    v->dir = FORWARD;
}

void displayPosition(Vehicle *v) {
    printf("Vehicle %d is at (%d, %d) facing %s\n", 
        v->id, v->x, v->y, 
        v->dir == FORWARD ? "FORWARD" :
        v->dir == BACKWARD ? "BACKWARD" :
        v->dir == LEFT ? "LEFT" : "RIGHT");
}

void moveVehicle(Vehicle *v, Direction d) {
    switch (d) {
        case FORWARD:
            v->y += MOVE_DISTANCE; 
            break;
        case BACKWARD:
            v->y -= MOVE_DISTANCE; 
            break;
        case LEFT:
            v->x -= MOVE_DISTANCE; 
            break;
        case RIGHT:
            v->x += MOVE_DISTANCE; 
            break;
    }
}

Direction randomDirection() {
    return rand() % 4;
}

void simulate(Vehicle vehicles[], int count) {
    for (int i = 0; i < count; i++) {
        Direction newDir = randomDirection();
        vehicles[i].dir = newDir;
        moveVehicle(&vehicles[i], newDir);
        displayPosition(&vehicles[i]);
    }
}

int main() {
    srand(time(0));
    Vehicle vehicles[MAX_VEHICLES];
    
    for (int i = 0; i < MAX_VEHICLES; i++) {
        initVehicle(&vehicles[i], i + 1);
        displayPosition(&vehicles[i]);
    }
    
    printf("\n--- Simulation Starting ---\n");
    for (int j = 0; j < 5; j++) {
        printf("\n--- Step %d ---\n", j + 1);
        simulate(vehicles, MAX_VEHICLES);
        sleep(1); // Delay for 1 second
    }
    
    printf("\n--- Simulation Ended ---\n");
    return 0;
}