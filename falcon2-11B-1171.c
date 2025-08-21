//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>

// Vehicle state
typedef struct {
    int x;
    int y;
    int direction;
} Vehicle;

// Vehicle control
void* controlVehicle(void* args) {
    Vehicle* vehicle = (Vehicle*)args;

    // Set initial state
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->direction = 0;

    // Move the vehicle in a square pattern
    for (int i = 0; i < 10; i++) {
        switch (vehicle->direction) {
            case 0: // Up
                vehicle->y += 1;
                break;
            case 1: // Down
                vehicle->y -= 1;
                break;
            case 2: // Left
                vehicle->x -= 1;
                break;
            case 3: // Right
                vehicle->x += 1;
                break;
        }
        printf("Vehicle at (%d, %d)\n", vehicle->x, vehicle->y);

        // Change direction after 2 seconds
        if (i % 2 == 0) {
            vehicle->direction = (vehicle->direction + 1) % 4;
        }
    }

    // Exit thread
    pthread_exit(NULL);
}

// User input thread
void* handleInput(void* args) {
    // Read user input
    char input;
    while ((input = getchar())!= EOF) {
        switch (input) {
            case 'w': // Up
                pthread_exit(NULL); // Exit thread
                break;
            case's': // Down
                pthread_exit(NULL); // Exit thread
                break;
            case 'a': // Left
                pthread_exit(NULL); // Exit thread
                break;
            case 'd': // Right
                pthread_exit(NULL); // Exit thread
                break;
        }
    }

    // Exit thread
    pthread_exit(NULL);
}

int main() {
    // Create vehicle
    Vehicle vehicle;
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;

    // Create control thread
    pthread_t controlThread;
    pthread_create(&controlThread, NULL, controlVehicle, &vehicle);

    // Create input thread
    pthread_t inputThread;
    pthread_create(&inputThread, NULL, handleInput, NULL);

    // Wait for control thread to finish
    pthread_join(controlThread, NULL);

    // Wait for input thread to finish
    pthread_join(inputThread, NULL);

    return 0;
}