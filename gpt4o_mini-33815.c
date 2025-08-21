//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define MAX_DISTANCE 100

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int speed;
    char direction[10];
} RCVehicle;

void initVehicle(RCVehicle *vehicle) {
    vehicle->position.x = 0;
    vehicle->position.y = 0;
    vehicle->speed = 0;
    strcpy(vehicle->direction, "None");
}

void displayStatus(RCVehicle *vehicle) {
    printf("Vehicle Position: (%d, %d)\n", vehicle->position.x, vehicle->position.y);
    printf("Current Speed: %d\n", vehicle->speed);
    printf("Current Direction: %s\n", vehicle->direction);
}

void moveForward(RCVehicle *vehicle) {
    vehicle->position.y += vehicle->speed;
    strcpy(vehicle->direction, "North");
}

void moveBackward(RCVehicle *vehicle) {
    vehicle->position.y -= vehicle->speed;
    strcpy(vehicle->direction, "South");
}

void moveLeft(RCVehicle *vehicle) {
    vehicle->position.x -= vehicle->speed;
    strcpy(vehicle->direction, "West");
}

void moveRight(RCVehicle *vehicle) {
    vehicle->position.x += vehicle->speed;
    strcpy(vehicle->direction, "East");
}

void adjustSpeed(RCVehicle *vehicle, int change) {
    vehicle->speed += change;
    if (vehicle->speed < 0) vehicle->speed = 0;
    if (vehicle->speed > MAX_DISTANCE) vehicle->speed = MAX_DISTANCE;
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

    int c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    return c != EOF ? c : -1;
}

int main() {
    RCVehicle vehicle;
    initVehicle(&vehicle);
    char command;

    printf("Remote Control Vehicle Simulation\n");
    printf("Commands:\n");
    printf("w - Move Forward\n");
    printf("s - Move Backward\n");
    printf("a - Move Left\n");
    printf("d - Move Right\n");
    printf("+ - Increase Speed\n");
    printf("- - Decrease Speed\n");
    printf("q - Quit\n");

    while (1) {
        displayStatus(&vehicle);
        printf("Enter command: ");
        command = kbhit();

        switch (command) {
            case 'w':
                moveForward(&vehicle);
                break;
            case 's':
                moveBackward(&vehicle);
                break;
            case 'a':
                moveLeft(&vehicle);
                break;
            case 'd':
                moveRight(&vehicle);
                break;
            case '+':
                adjustSpeed(&vehicle, 10);
                break;
            case '-':
                adjustSpeed(&vehicle, -10);
                break;
            case 'q':
                printf("Exiting simulation...\n");
                return 0;
            default:
                printf("Invalid command!\n");
                break;
        }
        usleep(200000); // Sleep for a bit to slow down the loop for readability
    }
    return 0;
}