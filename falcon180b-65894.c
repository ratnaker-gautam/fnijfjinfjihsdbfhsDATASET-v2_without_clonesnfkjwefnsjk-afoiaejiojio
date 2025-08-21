//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the maximum and minimum values for the drone's position and speed
#define MAX_DRONE_POS 1000
#define MIN_DRONE_POS -1000
#define MAX_DRONE_SPEED 300
#define MIN_DRONE_SPEED -300

// Define the structure of a drone
typedef struct {
    int posX;
    int posY;
    int speedX;
    int speedY;
} Drone;

// Define the main function
int main() {

    // Initialize the random seed
    srand(time(NULL));

    // Create the drone
    Drone drone = { rand() % MAX_DRONE_POS, rand() % MAX_DRONE_POS, rand() % MAX_DRONE_SPEED, rand() % MAX_DRONE_SPEED };

    // Print the initial position and speed of the drone
    printf("Initial position: (%d, %d)\n", drone.posX, drone.posY);
    printf("Initial speed: (%d, %d)\n", drone.speedX, drone.speedY);

    // Define the control functions
    void moveUp(Drone* drone) {
        if (drone->speedY < MAX_DRONE_SPEED) {
            drone->speedY += 1;
        }
    }

    void moveDown(Drone* drone) {
        if (drone->speedY > MIN_DRONE_SPEED) {
            drone->speedY -= 1;
        }
    }

    void moveLeft(Drone* drone) {
        if (drone->speedX < MAX_DRONE_SPEED) {
            drone->speedX += 1;
        }
    }

    void moveRight(Drone* drone) {
        if (drone->speedX > MIN_DRONE_SPEED) {
            drone->speedX -= 1;
        }
    }

    // Define the main loop
    while (1) {
        // Print the current position and speed of the drone
        printf("Current position: (%d, %d)\n", drone.posX, drone.posY);
        printf("Current speed: (%d, %d)\n", drone.speedX, drone.speedY);

        // Move the drone up
        moveUp(&drone);

        // Move the drone down
        moveDown(&drone);

        // Move the drone left
        moveLeft(&drone);

        // Move the drone right
        moveRight(&drone);

        // Wait for 50 milliseconds
        usleep(50000);
    }

    return 0;
}