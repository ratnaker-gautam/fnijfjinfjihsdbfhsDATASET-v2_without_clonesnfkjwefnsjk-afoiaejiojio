//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define MAX_ALTITUDE 500
#define MAX_DISTANCE 3000
#define IDLE 'I'
#define FORWARD 'F'
#define BACKWARD 'B'
#define LEFT 'L'
#define RIGHT 'R'

typedef struct {
    int altitude;
    int distance;
    char direction;
} Drone;

void initializeDrone(Drone *drone) {
    drone->altitude = 0;
    drone->distance = 0;
    drone->direction = IDLE;
}

void printStatus(Drone *drone) {
    printf("\n--- Drone Status ---\n");
    printf("Altitude: %d meters\n", drone->altitude);
    printf("Distance: %d meters\n", drone->distance);
    printf("Direction: %c\n", drone->direction);
    printf("---------------------\n");
}

void adjustAltitude(Drone *drone, int change) {
    drone->altitude += change;
    if (drone->altitude > MAX_ALTITUDE) {
        drone->altitude = MAX_ALTITUDE;
    } else if (drone->altitude < 0) {
        drone->altitude = 0;
    }
}

void moveDrone(Drone *drone, char command) {
    switch (command) {
        case FORWARD:
            if (drone->distance < MAX_DISTANCE) {
                drone->distance += 10;
            }
            drone->direction = FORWARD;
            break;
        case BACKWARD:
            if (drone->distance > 0) {
                drone->distance -= 10;
            }
            drone->direction = BACKWARD;
            break;
        case LEFT:
            drone->direction = LEFT;
            break;
        case RIGHT:
            drone->direction = RIGHT;
            break;
        case IDLE:
            drone->direction = IDLE;
            break;
        default:
            printf("Invalid command.\n");
            break;
    }
}

void signalHandler(int signal) {
    printf("Emergency! Drone shutting down...\n");
    exit(0);
}

void displayMenu() {
    printf("=== Drone Command Center ===\n");
    printf("1. Ascend\n");
    printf("2. Descend\n");
    printf("3. Move Forward\n");
    printf("4. Move Backward\n");
    printf("5. Move Left\n");
    printf("6. Move Right\n");
    printf("7. Idle\n");
    printf("8. Status Report\n");
    printf("9. Emergency Shutdown\n");
    printf("===========================\n");
}

int main() {
    Drone myDrone;
    initializeDrone(&myDrone);
    
    signal(SIGINT, signalHandler);
    
    char command;
    
    while (1) {
        displayMenu();
        printf("Enter command: ");
        command = getchar();
        getchar(); // Clear newline
        
        switch (command) {
            case '1':
                adjustAltitude(&myDrone, 20);
                break;
            case '2':
                adjustAltitude(&myDrone, -20);
                break;
            case '3':
                moveDrone(&myDrone, FORWARD);
                break;
            case '4':
                moveDrone(&myDrone, BACKWARD);
                break;
            case '5':
                moveDrone(&myDrone, LEFT);
                break;
            case '6':
                moveDrone(&myDrone, RIGHT);
                break;
            case '7':
                moveDrone(&myDrone, IDLE);
                break;
            case '8':
                printStatus(&myDrone);
                break;
            case '9':
                signalHandler(0);
                break;
            default:
                printf("Invalid input. Please try again.\n");
                break;
        }
        
        sleep(1); // Simulate delay for drone operations
    }

    return 0;
}