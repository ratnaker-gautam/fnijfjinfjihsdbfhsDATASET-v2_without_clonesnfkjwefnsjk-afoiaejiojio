//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int numVehicles = 100;
    int numLanes = 4;
    int vehicleSpeed = 60;
    int currentTime = 0;
    int nextTime = 1;

    struct vehicle {
        int lane;
        int speed;
        int arrivalTime;
        int departureTime;
    } vehicles[numVehicles];

    // Initialize vehicles
    for (int i = 0; i < numVehicles; i++) {
        vehicles[i].lane = 0;
        vehicles[i].speed = vehicleSpeed;
        vehicles[i].arrivalTime = currentTime;
        vehicles[i].departureTime = currentTime;
    }

    // Traffic flow simulation
    while (nextTime < 300) {
        // Update current time
        currentTime = nextTime;
        nextTime++;

        // Update vehicle positions
        for (int i = 0; i < numVehicles; i++) {
            int currentLane = vehicles[i].lane;
            int currentSpeed = vehicles[i].speed;
            int currentArrivalTime = vehicles[i].arrivalTime;
            int currentDepartureTime = vehicles[i].departureTime;

            // Determine new position based on speed and time
            if (currentSpeed > 0) {
                int newLane = (currentLane + currentSpeed / (numLanes - 1)) % numLanes;
                int newArrivalTime = currentArrivalTime + currentSpeed;
                int newDepartureTime = currentDepartureTime + currentSpeed;

                // Update vehicle positions
                vehicles[i].lane = newLane;
                vehicles[i].arrivalTime = newArrivalTime;
                vehicles[i].departureTime = newDepartureTime;

                // Check for collision
                int collision = 0;
                for (int j = 0; j < numVehicles; j++) {
                    if (j!= i) {
                        if (newLane == vehicles[j].lane && newArrivalTime == vehicles[j].arrivalTime) {
                            collision = 1;
                            break;
                        }
                    }
                }

                // Handle collision
                if (collision == 1) {
                    int newLane = (currentLane + 1) % numLanes;
                    int newArrivalTime = currentArrivalTime + currentSpeed / (numLanes - 1);
                    int newDepartureTime = currentDepartureTime + currentSpeed / (numLanes - 1);

                    // Update vehicle positions
                    vehicles[i].lane = newLane;
                    vehicles[i].arrivalTime = newArrivalTime;
                    vehicles[i].departureTime = newDepartureTime;
                }
            } else {
                vehicles[i].lane = currentLane;
                vehicles[i].arrivalTime = currentArrivalTime;
                vehicles[i].departureTime = currentDepartureTime;
            }
        }

        // Output vehicle positions
        printf("Time: %d\n", currentTime);
        printf("Vehicles: ");
        for (int i = 0; i < numVehicles; i++) {
            printf("Lane: %d, Speed: %d, Arrival Time: %d, Departure Time: %d\n", vehicles[i].lane, vehicles[i].speed, vehicles[i].arrivalTime, vehicles[i].departureTime);
        }
        printf("\n");
    }

    return 0;
}