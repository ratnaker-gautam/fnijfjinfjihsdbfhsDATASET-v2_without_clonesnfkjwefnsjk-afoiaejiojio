//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Drone Data Structure
typedef struct {
    int altitude;
    int speed;
    int direction;
} Drone;

// Drone Functions
void *flyDrone(void *arg);
void setDroneData(Drone *drone, int altitude, int speed, int direction);
void printDroneData(Drone drone);

// Main Function
int main() {
    pthread_t threadID;
    Drone myDrone;

    // Initialize Drone Data
    myDrone.altitude = 0;
    myDrone.speed = 0;
    myDrone.direction = 0;

    // Create Thread
    pthread_create(&threadID, NULL, flyDrone, (void *)&myDrone);

    // Wait for Thread to Finish
    pthread_join(threadID, NULL);

    return 0;
}

// Fly Drone Function
void *flyDrone(void *arg) {
    Drone *drone = (Drone *) arg;
    int i;

    // Fly the Drone
    for (i = 0; i < 10; i++) {
        drone->altitude += drone->speed;
        printf("Drone is flying at an altitude of %d meters.\n", drone->altitude);
        sleep(1);
    }

    // Land the Drone
    for (i = 0; i < 10; i++) {
        drone->altitude -= drone->speed;
        printf("Drone is landing at an altitude of %d meters.\n", drone->altitude);
        sleep(1);
    }

    return NULL;
}

// Set Drone Data Function
void setDroneData(Drone *drone, int altitude, int speed, int direction) {
    drone->altitude = altitude;
    drone->speed = speed;
    drone->direction = direction;
}

// Print Drone Data Function
void printDroneData(Drone drone) {
    printf("Drone Altitude: %d meters\n", drone.altitude);
    printf("Drone Speed: %d meters/second\n", drone.speed);
    printf("Drone Direction: %d degrees\n", drone.direction);
}