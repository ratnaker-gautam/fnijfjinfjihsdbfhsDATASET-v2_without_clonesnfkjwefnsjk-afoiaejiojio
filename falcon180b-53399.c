//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the speed of the remote control vehicle
#define SPEED 100

// Define the structure of the remote control vehicle
typedef struct {
    int x;
    int y;
    int direction;
    int speed;
} Vehicle;

// Function to initialize the remote control vehicle
void initVehicle(Vehicle* v) {
    // Set the initial position of the vehicle
    v->x = 0;
    v->y = 0;
    
    // Set the initial direction of the vehicle
    v->direction = 0;
    
    // Set the initial speed of the vehicle
    v->speed = SPEED;
}

// Function to move the remote control vehicle
void moveVehicle(Vehicle* v) {
    // Move the vehicle forward
    v->x += v->speed * cos(v->direction);
    v->y += v->speed * sin(v->direction);
}

// Function to turn the remote control vehicle
void turnVehicle(Vehicle* v, int angle) {
    // Calculate the new direction of the vehicle
    v->direction += angle;
    
    // Wrap the direction around if it goes out of bounds
    if (v->direction < 0) {
        v->direction += 360;
    } else if (v->direction > 360) {
        v->direction -= 360;
    }
}

// Function to draw the remote control vehicle
void drawVehicle(Vehicle* v) {
    // Draw the body of the vehicle
    printf("+---+");
    
    // Draw the wheels of the vehicle
    printf("|   |");
    printf("|   |");
}

// Function to simulate the remote control vehicle
void simulateVehicle(Vehicle* v, int time) {
    // Move the vehicle forward
    moveVehicle(v);
    
    // Turn the vehicle if necessary
    if (time % 10 == 0) {
        turnVehicle(v, 5);
    }
    
    // Draw the vehicle
    drawVehicle(v);
}

// Main function
int main() {
    // Initialize the remote control vehicle
    Vehicle v;
    initVehicle(&v);
    
    // Simulate the remote control vehicle
    int time = 0;
    while (time < 10000) {
        simulateVehicle(&v, time);
        time++;
        printf("\n");
    }
    
    return 0;
}