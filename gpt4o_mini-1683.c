//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    VEHICLE_RED,
    VEHICLE_GREEN,
    VEHICLE_YELLOW
} VehicleState;

typedef enum {
    PEDESTRIAN_RED,
    PEDESTRIAN_GREEN
} PedestrianState;

void displayTrafficLight(VehicleState vehicleState, PedestrianState pedestrianState) {
    printf("\033[H\033[J"); // Clear the console
    printf("Traffic Light Controller\n");
    printf("Vehicle Light: ");
    switch (vehicleState) {
        case VEHICLE_GREEN:
            printf("GREEN\n");
            break;
        case VEHICLE_YELLOW:
            printf("YELLOW\n");
            break;
        case VEHICLE_RED:
            printf("RED\n");
            break;
    }

    printf("Pedestrian Light: ");
    switch (pedestrianState) {
        case PEDESTRIAN_GREEN:
            printf("GREEN\n");
            break;
        case PEDESTRIAN_RED:
            printf("RED\n");
            break;
    }

    fflush(stdout);
}

int main() {
    VehicleState vehicleState = VEHICLE_RED;
    PedestrianState pedestrianState = PEDESTRIAN_GREEN;

    while (1) {
        // Vehicle Green Light
        vehicleState = VEHICLE_GREEN;
        pedestrianState = PEDESTRIAN_RED;
        displayTrafficLight(vehicleState, pedestrianState);
        sleep(10); // Green light for vehicles for 10 seconds

        // Vehicle Yellow Light
        vehicleState = VEHICLE_YELLOW;
        displayTrafficLight(vehicleState, pedestrianState);
        sleep(3); // Yellow light for vehicles for 3 seconds

        // Vehicle Red Light
        vehicleState = VEHICLE_RED;
        pedestrianState = PEDESTRIAN_GREEN;
        displayTrafficLight(vehicleState, pedestrianState);
        sleep(10); // Red light for vehicles, green for pedestrians for 10 seconds

        // Reset states and repeat
        vehicleState = VEHICLE_RED;
        pedestrianState = PEDESTRIAN_RED;
        displayTrafficLight(vehicleState, pedestrianState);
        sleep(1); // Short delay before next cycle
    }

    return 0; // Although this line will never be reached
}