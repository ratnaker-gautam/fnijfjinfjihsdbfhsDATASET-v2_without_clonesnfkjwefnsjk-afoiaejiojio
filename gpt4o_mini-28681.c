//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_DISTANCE 100
#define MAX_SPEED 5
#define COMMAND_STOP 's'
#define COMMAND_FORWARD 'w'
#define COMMAND_BACKWARD 'x'
#define COMMAND_LEFT 'a'
#define COMMAND_RIGHT 'd'

typedef struct {
    int distance;
    int speed;
    char direction;
} Vehicle;

void clearScreen() {
    // Clear the console using ANSI escape codes
    printf("\033[H\033[J");
}

void renderVehicle(Vehicle vehicle) {
    clearScreen();
    printf("Vehicle Simulation\n");
    printf("Distance: %d\n", vehicle.distance);
    printf("Speed: %d\n", vehicle.speed);
    switch(vehicle.direction) {
        case COMMAND_FORWARD:
            printf("Direction: Forward\n");
            break;
        case COMMAND_BACKWARD:
            printf("Direction: Backward\n");
            break;
        case COMMAND_LEFT:
            printf("Direction: Left\n");
            break;
        case COMMAND_RIGHT:
            printf("Direction: Right\n");
            break;
        default:
            printf("Direction: Stationary\n");
            break;
    }
    printf("\nControl the vehicle:\n");
    printf("  w - Move Forward\n");
    printf("  x - Move Backward\n");
    printf("  a - Turn Left\n");
    printf("  d - Turn Right\n");
    printf("  s - Stop\n");
    printf("  q - Quit\n");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void updateVehicle(Vehicle *vehicle) {
    if (vehicle->distance < MAX_DISTANCE) {
        vehicle->distance += vehicle->speed;
    } else {
        vehicle->distance = MAX_DISTANCE; // Cap at max distance
    }
}

void controlVehicle(Vehicle *vehicle) {
    if (kbhit()) {
        char command = getchar();
        switch (command) {
            case COMMAND_FORWARD:
                vehicle->direction = COMMAND_FORWARD;
                vehicle->speed = MAX_SPEED;
                break;
            case COMMAND_BACKWARD:
                vehicle->direction = COMMAND_BACKWARD;
                vehicle->speed = MAX_SPEED;
                break;
            case COMMAND_LEFT:
                vehicle->direction = COMMAND_LEFT;
                vehicle->speed = 0; // Turn in place
                break;
            case COMMAND_RIGHT:
                vehicle->direction = COMMAND_RIGHT;
                vehicle->speed = 0; // Turn in place
                break;
            case COMMAND_STOP:
                vehicle->direction = 0;
                vehicle->speed = 0;
                break;
            case 'q':
                vehicle->distance = MAX_DISTANCE; // Exit condition
                break;
            default:
                break;
        }
    }
}

int main() {
    Vehicle vehicle = {0, 0, 0};

    while (vehicle.distance < MAX_DISTANCE) {
        renderVehicle(vehicle);
        controlVehicle(&vehicle);
        updateVehicle(&vehicle);
        usleep(100000); // Sleep for 0.1 seconds
    }

    clearScreen();
    printf("Vehicle has reached its maximum distance!\n");
    return 0;
}