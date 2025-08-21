//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // for sleep function

// Drone structure
typedef struct {
    float altitude; // in meters
    float speed;    // in m/s
    float direction; // in degrees
} Drone;

// Function to display the current status of the drone
void displayStatus(Drone *drone) {
    printf("\n== Drone Status ==\n");
    printf("Altitude: %.2f meters\n", drone->altitude);
    printf("Speed: %.2f m/s\n", drone->speed);
    printf("Direction: %.2f degrees\n", drone->direction);
    printf("===================\n");
}

// Function to take off
void takeOff(Drone *drone) {
    drone->altitude += 10.0; // increase altitude
    drone->speed = 5.0; // set speed on takeoff
    printf("Drone taking off...\n");
    sleep(1);
}

// Function to land
void land(Drone *drone) {
    if (drone->altitude > 0) {
        printf("Drone landing...\n");
        drone->altitude -= 10.0; // decrease altitude
        if (drone->altitude < 0) {
            drone->altitude = 0;
        }
    } else {
        printf("Drone is already on the ground.\n");
    }
    sleep(1);
}

// Function to fly forward
void flyForward(Drone *drone) {
    printf("Drone flying forward...\n");
    drone->altitude += 5.0; // gain some height
    drone->speed += 2.0; // increase speed
    sleep(1);
}

// Function to change direction
void changeDirection(Drone *drone, float newDirection) {
    drone->direction = newDirection;
    printf("Drone changing direction to %.2f degrees...\n", newDirection);
    sleep(1);
}

// Main Function 
int main() {
    Drone myDrone = {0, 0, 0}; // Initialize the drone
    char command[50];

    printf("Welcome to the Drone Remote Control!\n");
    printf("You can control your drone with the following commands:\n");
    printf("1. takeoff\n");
    printf("2. land\n");
    printf("3. fly forward\n");
    printf("4. change direction <degrees>\n");
    printf("5. status\n");
    printf("6. exit\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // remove newline character

        if (strcmp(command, "takeoff") == 0) {
            takeOff(&myDrone);
        } else if (strcmp(command, "land") == 0) {
            land(&myDrone);
        } else if (strcmp(command, "fly forward") == 0) {
            flyForward(&myDrone);
        } else if (strncmp(command, "change direction", 16) == 0) {
            float angle;
            sscanf(command + 17, "%f", &angle);
            changeDirection(&myDrone, angle);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&myDrone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Drone Remote Control. Safe flying!\n");
            break;
        } else {
            printf("Unknown command. Please try again!\n");
        }
    }

    return 0;
}