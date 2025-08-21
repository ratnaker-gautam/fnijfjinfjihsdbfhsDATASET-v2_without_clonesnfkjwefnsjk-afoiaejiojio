//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

// Define the vehicle structure
typedef struct Vehicle
{
    int x;
    int y;
    int heading;
    int speed;
} Vehicle;

// Function to move the vehicle
void moveVehicle(Vehicle *vehicle, int direction, int distance)
{
    switch (direction)
    {
        case 0:
            vehicle->x += distance;
            break;
        case 1:
            vehicle->y += distance;
            break;
        case 2:
            vehicle->heading += distance;
            break;
        case 3:
            vehicle->speed += distance;
            break;
    }
}

int main()
{
    // Create a vehicle
    Vehicle vehicle;
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.heading = 0;
    vehicle.speed = 0;

    // Move the vehicle
    moveVehicle(&vehicle, 0, 10);
    moveVehicle(&vehicle, 1, 5);
    moveVehicle(&vehicle, 2, 3);
    moveVehicle(&vehicle, 3, 2);

    // Print the vehicle's position
    printf("x: %d, y: %d, heading: %d, speed: %d\n", vehicle.x, vehicle.y, vehicle.heading, vehicle.speed);

    return 0;
}