//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    int speed;
    char direction[10];
} RemoteControlCar;

void initializeCar(RemoteControlCar* car) {
    car->speed = 0;
    strcpy(car->direction, "stopped");
}

void setSpeed(RemoteControlCar* car, int speed) {
    car->speed = speed;
    if(speed > 0) {
        printf("Vroom! Speed is set to %d km/h!\n", speed);
    } else {
        printf("The car has come to a halt, ready to chill!\n");
    }
}

void changeDirection(RemoteControlCar* car, const char* direction) {
    strcpy(car->direction, direction);
    printf("Turning %s!\n", direction);
}

void drive(RemoteControlCar* car) {
    if(car->speed == 0) {
        printf("The car is not moving. Start it up first!\n");
    } else {
        printf("Driving %s at %d km/h!\n", car->direction, car->speed);
    }
}

void status(RemoteControlCar* car) {
    printf("Current speed: %d km/h, Direction: %s\n", car->speed, car->direction);
}

int main() {
    RemoteControlCar myCar;
    initializeCar(&myCar);
    
    char command[50];
    int speed;

    printf("Welcome to the Remote Control Car Simulator!\n");
    printf("Commands: set speed <num>, turn <left/right>, drive, status, exit\n");

    while(1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        
        if (strncmp(command, "set speed", 9) == 0) {
            sscanf(command + 10, "%d", &speed);
            setSpeed(&myCar, speed);
        } else if (strncmp(command, "turn", 4) == 0) {
            if(strstr(command, "left")) {
                changeDirection(&myCar, "left");
            } else if(strstr(command, "right")) {
                changeDirection(&myCar, "right");
            } else {
                printf("Please specify a valid direction: left or right.\n");
            }
        } else if (strcmp(command, "drive\n") == 0) {
            drive(&myCar);
        } else if (strcmp(command, "status\n") == 0) {
            status(&myCar);
        } else if (strcmp(command, "exit\n") == 0) {
            printf("Exiting the simulation. Keep on rolling!\n");
            break;
        } else {
            printf("Invalid command! Try again.\n");
        }

        sleep(1); // Simulate a little pause for the user experience
    }

    return 0;
}