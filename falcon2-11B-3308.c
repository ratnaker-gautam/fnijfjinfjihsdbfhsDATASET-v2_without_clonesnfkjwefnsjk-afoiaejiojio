//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: portable
#include <stdio.h>

// Define vehicle structure
typedef struct {
    int x;
    int y;
    int orientation;
} Vehicle;

// Define Remote control Vehicle structure
typedef struct {
    Vehicle v;
    int speed;
} RemoteVehicle;

int main() {
    RemoteVehicle rc = {.v = {.x = 0,.y = 0,.orientation = 0},.speed = 0};
    
    // Function to move vehicle forward
    void moveForward() {
        rc.v.orientation = 1;
        rc.speed = 1;
    }
    
    // Function to move vehicle backward
    void moveBackward() {
        rc.v.orientation = -1;
        rc.speed = 1;
    }
    
    // Function to turn vehicle left
    void turnLeft() {
        rc.v.orientation = -1;
        rc.speed = 0;
    }
    
    // Function to turn vehicle right
    void turnRight() {
        rc.v.orientation = 1;
        rc.speed = 0;
    }
    
    // Function to stop vehicle
    void stop() {
        rc.v.orientation = 0;
        rc.speed = 0;
    }
    
    // Main loop
    while (1) {
        printf("Enter command (f,b,l,r,s): ");
        char command[4];
        fgets(command, sizeof(command), stdin);
        
        if (strcmp(command, "f") == 0) {
            moveForward();
        } else if (strcmp(command, "b") == 0) {
            moveBackward();
        } else if (strcmp(command, "l") == 0) {
            turnLeft();
        } else if (strcmp(command, "r") == 0) {
            turnRight();
        } else if (strcmp(command, "s") == 0) {
            stop();
        } else {
            printf("Invalid command.\n");
        }
    }
    
    return 0;
}