//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.1
#define DRIVE_ANGLE 5.0
#define TURN_SPEED 0.5
#define MOVE_SPEED 0.5
#define TURN_RATE 0.1
#define MOVE_RATE 0.1
#define TURN_LIMIT 90.0
#define MOVE_LIMIT 10.0

typedef struct {
    float x;
    float y;
    float angle;
} point;

typedef struct {
    float x;
    float y;
} point2;

typedef struct {
    point start;
    point end;
} line;

typedef struct {
    point2 location;
    int orientation;
} vehicle;

int main() {
    // Create a random line for the vehicle to follow
    srand(time(NULL));
    line line1;
    line1.start.x = (float)rand() / (float)RAND_MAX;
    line1.start.y = (float)rand() / (float)RAND_MAX;
    line1.end.x = (float)rand() / (float)RAND_MAX;
    line1.end.y = (float)rand() / (float)RAND_MAX;
    
    // Create the vehicle
    vehicle vehicle1;
    vehicle1.location.x = 0.0;
    vehicle1.location.y = 0.0;
    vehicle1.orientation = 0;
    
    // Main loop
    while (1) {
        // Update the vehicle's position
        vehicle1.location.x += (float)(sin(vehicle1.orientation) * MOVE_SPEED);
        vehicle1.location.y += (float)(cos(vehicle1.orientation) * MOVE_SPEED);
        
        // Check for boundaries
        if (vehicle1.location.x > MOVE_LIMIT || vehicle1.location.x < -MOVE_LIMIT ||
            vehicle1.location.y > MOVE_LIMIT || vehicle1.location.y < -MOVE_LIMIT) {
            // Reverse the direction of movement
            if (vehicle1.location.x > MOVE_LIMIT) {
                vehicle1.location.x = -MOVE_LIMIT;
            } else {
                vehicle1.location.x = MOVE_LIMIT;
            }
            if (vehicle1.location.y > MOVE_LIMIT) {
                vehicle1.location.y = -MOVE_LIMIT;
            } else {
                vehicle1.location.y = MOVE_LIMIT;
            }
        }
        
        // Update the vehicle's orientation
        vehicle1.orientation += TURN_RATE;
        
        // Check for limits on orientation
        if (vehicle1.orientation > TURN_LIMIT) {
            vehicle1.orientation = TURN_LIMIT;
        } else if (vehicle1.orientation < -TURN_LIMIT) {
            vehicle1.orientation = -TURN_LIMIT;
        }
        
        // Check if the vehicle is on the line
        float dist = sqrt((vehicle1.location.x - line1.start.x) * (vehicle1.location.x - line1.start.x) + (vehicle1.location.y - line1.start.y) * (vehicle1.location.y - line1.start.y));
        if (dist <= WHEEL_RADIUS * 2) {
            // The vehicle is on the line, move forward
            vehicle1.location.x += (float)(sin(vehicle1.orientation) * MOVE_SPEED);
            vehicle1.location.y += (float)(cos(vehicle1.orientation) * MOVE_SPEED);
        }
        
        // Check if the vehicle is at the end of the line
        if (dist >= WHEEL_RADIUS * 2) {
            // The vehicle is at the end of the line, reverse direction
            vehicle1.orientation = -vehicle1.orientation;
        }
        
        // Draw the vehicle and line
        printf("Vehicle location: (%f, %f)\n", vehicle1.location.x, vehicle1.location.y);
        printf("Vehicle orientation: %f\n", vehicle1.orientation);
        printf("Line: (%f, %f) -> (%f, %f)\n", line1.start.x, line1.start.y, line1.end.x, line1.end.y);
        printf("\n");
    }
    
    return 0;
}