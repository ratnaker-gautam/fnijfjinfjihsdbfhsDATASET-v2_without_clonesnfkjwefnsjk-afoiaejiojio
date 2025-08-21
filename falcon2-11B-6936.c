//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    // Create a remote control vehicle simulation
    int rc_vehicle = fork();
    
    if (rc_vehicle == 0) {
        // Child process - simulate the vehicle
        printf("Child process started\n");
        
        // Simulate movement
        printf("Moving forward\n");
        sleep(2);
        printf("Moving backward\n");
        sleep(2);
        printf("Turning left\n");
        sleep(2);
        printf("Turning right\n");
        sleep(2);
        
        // Exit the child process
        printf("Child process exiting\n");
        exit(0);
    } else if (rc_vehicle > 0) {
        // Parent process - receive input from the user
        printf("Parent process waiting for input\n");
        
        char command[100];
        fgets(command, sizeof(command), stdin);
        
        if (strcmp(command, "forward") == 0) {
            printf("Moving forward\n");
            sleep(2);
        } else if (strcmp(command, "backward") == 0) {
            printf("Moving backward\n");
            sleep(2);
        } else if (strcmp(command, "left") == 0) {
            printf("Turning left\n");
            sleep(2);
        } else if (strcmp(command, "right") == 0) {
            printf("Turning right\n");
            sleep(2);
        } else {
            printf("Invalid command\n");
        }
        
        printf("Parent process exiting\n");
        exit(0);
    } else {
        // Fork failed
        printf("Fork failed\n");
        exit(1);
    }
}