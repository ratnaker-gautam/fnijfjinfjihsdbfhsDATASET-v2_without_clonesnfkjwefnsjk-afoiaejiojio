//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10

// Vehicle States
typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} VehicleState;

// Structure to hold vehicle information
typedef struct {
    int x, y;
    VehicleState state;
} Vehicle;

// Function to configure terminal for non-blocking input
void configureTerminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

// Function to reset terminal to default
void resetTerminal() {
    struct termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    oldt.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

// Function to clear the console
void clearConsole() {
    printf("\033[H\033[J");
}

// Function to display the grid and vehicle position
void displayGrid(Vehicle* vehicle) {
    clearConsole();

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == vehicle->y && j == vehicle->x) {
                printf("V "); // Vehicle symbol
            } else {
                printf(". "); // Empty space
            }
        }
        printf("\n");
    }

    printf("Current State: ");
    switch (vehicle->state) {
        case FORWARD: printf("Moving Forward!\n"); break;
        case BACKWARD: printf("Moving Backward!\n"); break;
        case LEFT: printf("Turning Left!\n"); break;
        case RIGHT: printf("Turning Right!\n"); break;
        case STOP: printf("Stopped.\n"); break;
    }
}

// Function to update vehicle position
void updateVehiclePosition(Vehicle* vehicle) {
    switch (vehicle->state) {
        case FORWARD:
            if (vehicle->y > 0) vehicle->y--;
            break;
        case BACKWARD:
            if (vehicle->y < GRID_SIZE - 1) vehicle->y++;
            break;
        case LEFT:
            if (vehicle->x > 0) vehicle->x--;
            break;
        case RIGHT:
            if (vehicle->x < GRID_SIZE - 1) vehicle->x++;
            break;
        case STOP:
            // Do nothing
            break;
    }
}

// Function to read a character without waiting for Enter
int getch() {
    int ch;
    if (read(STDIN_FILENO, &ch, 1) < 0) {
        return -1;
    }
    return ch;
}

int main() {
    Vehicle vehicle = {0, 0, STOP};
    int ch;

    configureTerminal();

    printf("Welcome to the Energetic RC Vehicle Simulation!\n");
    printf("Use WASD to control the vehicle:\n");
    printf("W: Forward, A: Left, S: Backward, D: Right, Q: Quit\n");

    while (1) {
        displayGrid(&vehicle);
        updateVehiclePosition(&vehicle);
        ch = getch();

        switch (ch) {
            case 'w':
            case 'W':
                vehicle.state = FORWARD;
                break;
            case 's':
            case 'S':
                vehicle.state = BACKWARD;
                break;
            case 'a':
            case 'A':
                vehicle.state = LEFT;
                break;
            case 'd':
            case 'D':
                vehicle.state = RIGHT;
                break;
            case 'q':
            case 'Q':
                vehicle.state = STOP;
                resetTerminal();
                printf("Exiting the simulation. Goodbye!\n");
                exit(0);
            default:
                vehicle.state = STOP;
                break;
        }
        usleep(200000); // Sleep for 200 ms to control simulation speed
    }

    resetTerminal();
    return 0;
}