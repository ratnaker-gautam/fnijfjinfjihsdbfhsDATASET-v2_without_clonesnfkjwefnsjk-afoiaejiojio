//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a point in 2D space
typedef struct Point {
    double x;
    double y;
} Point;

// Structure to represent a GPS receiver
typedef struct GPSReceiver {
    Point currentLocation;  // Current location of the receiver
    double speed;           // Speed of the receiver in meters per second
    double heading;         // Heading of the receiver in degrees
} GPSReceiver;

// Function to initialize a GPS receiver
void initGPSReceiver(GPSReceiver *receiver, Point initialLocation, double speed, double heading) {
    receiver->currentLocation = initialLocation;
    receiver->speed = speed;
    receiver->heading = heading;
}

// Function to update the location of a GPS receiver
void updateGPSLocation(GPSReceiver *receiver, double timeStep) {
    // Convert heading to radians
    double headingRadians = receiver->heading * M_PI / 180.0;

    // Update the location of the receiver
    receiver->currentLocation.x += receiver->speed * timeStep * cos(headingRadians);
    receiver->currentLocation.y += receiver->speed * timeStep * sin(headingRadians);
}

// Function to simulate a GPS navigation system
void simulateGPSNavigation(GPSReceiver *receiver, Point destination, double timeStep) {
    // Base case: the receiver has reached the destination
    if (receiver->currentLocation.x == destination.x && receiver->currentLocation.y == destination.y) {
        printf("Destination reached!\n");
        return;
    }

    // Recursive case: the receiver has not yet reached the destination
    else {
        // Update the location of the receiver
        updateGPSLocation(receiver, timeStep);

        // Calculate the distance between the receiver and the destination
        double distanceToDestination = sqrt(pow(receiver->currentLocation.x - destination.x, 2) + pow(receiver->currentLocation.y - destination.y, 2));

        // Calculate the heading towards the destination
        double headingToDestination = atan2(destination.y - receiver->currentLocation.y, destination.x - receiver->currentLocation.x) * 180.0 / M_PI;

        // Adjust the heading of the receiver if necessary
        if (fabs(headingToDestination - receiver->heading) > 180.0) {
            receiver->heading += 360.0;
        }
        else if (headingToDestination < 0.0) {
            receiver->heading -= 360.0;
        }

        // Recursive call to simulate the next time step
        simulateGPSNavigation(receiver, destination, timeStep);
    }
}

// Main function
int main() {
    // Initialize the GPS receiver
    GPSReceiver receiver;
    Point initialLocation = {0.0, 0.0};
    double speed = 10.0;  // in meters per second
    double heading = 90.0;  // in degrees
    initGPSReceiver(&receiver, initialLocation, speed, heading);

    // Define the destination
    Point destination = {100.0, 100.0};

    // Simulate the GPS navigation system
    double timeStep = 1.0;  // in seconds
    simulateGPSNavigation(&receiver, destination, timeStep);

    return 0;
}