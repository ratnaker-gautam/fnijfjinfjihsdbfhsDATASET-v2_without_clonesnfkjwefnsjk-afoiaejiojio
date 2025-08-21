//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

// Define the remote control vehicle structure
typedef struct {
    char name[50];
    int speed;
    int direction; // 0: stopped, 1: forward, 2: backward
} Vehicle;

// Function to initialize the vehicle
void initVehicle(Vehicle *v, const char *name) {
    strcpy(v->name, name);
    v->speed = 0;
    v->direction = 0;
}

// Function to set the speed of the vehicle
void setSpeed(Vehicle *v, int speed) {
    v->speed = speed;
}

// Function to set the direction of the vehicle
void setDirection(Vehicle *v, int direction) {
    if (direction >= 0 && direction <= 2) {
        v->direction = direction;
    } else {
        printf("Invalid direction!\n");
    }
}

// Function to display the status of the vehicle
void displayStatus(const Vehicle *v) {
    printf("Vehicle Name: %s\n", v->name);
    printf("Current Speed: %d\n", v->speed);
    
    const char *directionStr;
    switch (v->direction) {
        case 0: directionStr = "Stopped"; break;
        case 1: directionStr = "Moving Forward"; break;
        case 2: directionStr = "Moving Backward"; break;
        default: directionStr = "Unknown"; break;
    }
    
    printf("Current Direction: %s\n", directionStr);
}

// Function to capture keyboard input without waiting for the Enter key
char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

// Function to control the vehicle
void controlVehicle(Vehicle *v) {
    char command;
    printf("Control the vehicle using:\n");
    printf("w - Accelerate\n");
    printf("s - Decelerate\n");
    printf("a - Turn Left\n");
    printf("d - Turn Right\n");
    printf("x - Stop\n");
    printf("q - Quit\n");

    while (1) {
        command = getch();
        
        switch (command) {
            case 'w':
                setSpeed(v, v->speed + 1);
                if (v->direction == 0) setDirection(v, 1);
                break;
            case 's':
                if (v->speed > 0) setSpeed(v, v->speed - 1);
                break;
            case 'a':
                if (v->direction == 1) {
                    setDirection(v, 0); // From forward to stopped
                } else {
                    setDirection(v, 2); // To backward
                }
                break;
            case 'd':
                if (v->direction == 2) {
                    setDirection(v, 0); // From backward to stopped
                } else {
                    setDirection(v, 1); // To forward
                }
                break;
            case 'x':
                setDirection(v, 0);
                setSpeed(v, 0);
                break;
            case 'q':
                printf("Quitting control.\n");
                return;
            default:
                printf("Unknown command! Please try again.\n");
        }

        displayStatus(v);
        usleep(500000); // sleep for 0.5 seconds for readability
    }
}

int main() {
    Vehicle myVehicle;
    initVehicle(&myVehicle, "Awesome Car");
    
    printf("Welcome to the Remote Control Vehicle Simulator!\n");
    printf("Get ready to take control of your %s!\n", myVehicle.name);
    
    controlVehicle(&myVehicle);
    
    printf("Thank you for using the simulator! Goodbye!\n");
    return 0;
}