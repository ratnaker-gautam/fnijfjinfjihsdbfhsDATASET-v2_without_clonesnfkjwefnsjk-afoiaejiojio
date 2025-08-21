//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define the remote control vehicle's state
typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} VehicleState;

// Initialize the remote control vehicle's state
VehicleState initState() {
    VehicleState state;
    state.x = 0;
    state.y = 0;
    state.speed = 0;
    state.direction = 0;
    return state;
}

// Update the remote control vehicle's state based on user input
VehicleState updateState(VehicleState state, char input) {
    switch(input) {
        case 'w':
            state.direction = 0;
            state.speed = 10;
            break;
        case 'a':
            state.direction = 1;
            state.speed = 10;
            break;
        case's':
            state.direction = 2;
            state.speed = 10;
            break;
        case 'd':
            state.direction = 3;
            state.speed = 10;
            break;
        case 'q':
            state.speed = 0;
            break;
        default:
            state.speed = 0;
            break;
    }
    return state;
}

// Move the remote control vehicle based on its state
void moveVehicle(VehicleState state) {
    int dx, dy;
    switch(state.direction) {
        case 0:
            dx = 0;
            dy = -state.speed;
            break;
        case 1:
            dx = state.speed;
            dy = 0;
            break;
        case 2:
            dx = 0;
            dy = state.speed;
            break;
        case 3:
            dx = -state.speed;
            dy = 0;
            break;
    }
    state.x += dx;
    state.y += dy;
}

// Display the remote control vehicle's current state
void displayState(VehicleState state) {
    printf("X: %d, Y: %d, Speed: %d, Direction: %d\n", state.x, state.y, state.speed, state.direction);
}

// Main function
int main() {
    srand(time(NULL));
    VehicleState state = initState();
    while(true) {
        system("clear");
        displayState(state);
        char input = getchar();
        state = updateState(state, input);
        moveVehicle(state);
        usleep(100000);
    }
    return 0;
}