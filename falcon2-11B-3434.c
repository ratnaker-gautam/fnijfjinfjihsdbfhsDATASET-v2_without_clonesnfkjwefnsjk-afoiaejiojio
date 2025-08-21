//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define struct for door object
struct door {
    char name[20];
    int state; // 0 for closed, 1 for open
};

// Define struct for light object
struct light {
    char name[20];
    int state; // 0 for off, 1 for on
};

int main() {
    struct door mydoor;
    struct light mylight;
    
    // Initialize objects
    strcpy(mydoor.name, "Front Door");
    mydoor.state = 0;
    
    strcpy(mylight.name, "Living Room Light");
    mylight.state = 0;
    
    // Main program loop
    while (1) {
        // Check if user wants to open/close door
        printf("Enter 'open' to open door, 'close' to close door, or 'exit' to quit:\n");
        char command[20];
        scanf("%s", command);
        if (!strcmp(command, "open")) {
            mydoor.state = 1;
        } else if (!strcmp(command, "close")) {
            mydoor.state = 0;
        } else if (!strcmp(command, "exit")) {
            break;
        } else {
            printf("Invalid command!\n");
        }
        
        // Check if user wants to turn on/off light
        printf("Enter 'on' to turn light on, 'off' to turn light off, or 'exit' to quit:\n");
        scanf("%s", command);
        if (!strcmp(command, "on")) {
            mylight.state = 1;
        } else if (!strcmp(command, "off")) {
            mylight.state = 0;
        } else if (!strcmp(command, "exit")) {
            break;
        } else {
            printf("Invalid command!\n");
        }
        
        // Print current state of objects
        printf("Door state: %s\n", mydoor.state? "open" : "closed");
        printf("Light state: %s\n", mylight.state? "on" : "off");
        
        // Sleep for 1 second
        sleep(1);
    }
    
    return 0;
}