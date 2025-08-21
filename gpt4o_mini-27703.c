//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_HEIGHT 100
#define MIN_HEIGHT 0
#define MAX_DISTANCE 1000
#define MIN_DISTANCE 0

typedef struct {
    int height; // Height of the drone
    int distance; // Distance from the starting point
} Drone;

void takeOff(Drone *drone);
void land(Drone *drone);
void moveForward(Drone *drone, int distance);
void moveBackward(Drone *drone, int distance);
void checkStatus(Drone drone);
void fly(Drone *drone, int height, int distance);

void takeOff(Drone *drone) {
    if (drone->height < MIN_HEIGHT) {
        drone->height = MIN_HEIGHT;
    }
    if (drone->height < MAX_HEIGHT) {
        drone->height += 10;
        printf("Taking off. Current height: %d meters\n", drone->height);
        takeOff(drone);
    }
}

void land(Drone *drone) {
    if (drone->height > MIN_HEIGHT) {
        drone->height -= 10;
        printf("Landing. Current height: %d meters\n", drone->height);
        land(drone);
    } else {
        printf("Drone has landed safely.\n");
    }
}

void moveForward(Drone *drone, int distance) {
    if (drone->distance < MAX_DISTANCE) {
        drone->distance += distance;
        printf("Moving forward. Current distance: %d meters\n", drone->distance);
        moveForward(drone, distance);
    } else {
        printf("Maximum distance reached. Cannot move forward.\n");
    }
}

void moveBackward(Drone *drone, int distance) {
    if (drone->distance > MIN_DISTANCE) {
        drone->distance -= distance;
        printf("Moving backward. Current distance: %d meters\n", drone->distance);
        moveBackward(drone, distance);
    } else {
        printf("Minimum distance reached. Cannot move backward.\n");
    }
}

void checkStatus(Drone drone) {
    printf("Drone Status:\n");
    printf("Height: %d meters\n", drone.height);
    printf("Distance from start: %d meters\n", drone.distance);
}

void fly(Drone *drone, int height, int distance) {
    if (height > 0 || distance > 0) {
        if (height > 0) {
            takeOff(drone);
            fly(drone, height - 10, distance);
        } else if (distance > 0) {
            moveForward(drone, distance > 50 ? 50 : distance);
            fly(drone, height, distance - 50);
        }
    }
}

int main() {
    Drone myDrone = {0, 0}; // Initialize drone at height 0 and distance 0
    int heightToFly = 50; // Target height
    int distanceToFly = 200; // Target distance

    printf("Starting drone operation...\n");
    
    fly(&myDrone, heightToFly, distanceToFly);
    checkStatus(myDrone);
    
    printf("Initiating landing...\n");
    land(&myDrone);
    checkStatus(myDrone);

    return 0;
}