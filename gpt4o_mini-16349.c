//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep
#include <termios.h>
#include <fcntl.h>

// Vehicle struct to hold vehicle information
typedef struct {
    int x;
    int y;
} Vehicle;

// Function to get a character without waiting for the Enter key
char getch(void) {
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

// Function to display the position of the vehicle
void display_position(Vehicle *v) {
    printf("\rVehicle Position -> X: %d | Y: %d ", v->x, v->y);
    fflush(stdout);
}

// Move the vehicle based on user input
void move_vehicle(Vehicle *v, char direction) {
    switch (direction) {
        case 'w': // forward
            v->y++;
            printf("\nMoving Forward...");
            break;
        case 's': // backward
            v->y--;
            printf("\nMoving Backward...");
            break;
        case 'a': // left
            v->x--;
            printf("\nTurning Left...");
            break;
        case 'd': // right
            v->x++;
            printf("\nTurning Right...");
            break;
        case 'q': // quit
            printf("\nExiting simulation...");
            exit(0);
            break;
        default:
            printf("\nInvalid command! Use 'w', 'a', 's', 'd' to control the vehicle, or 'q' to quit.");
            break;
    }
}

// Main function for vehicle simulation
int main() {
    Vehicle rc_vehicle = {0, 0};  // Initialize the vehicle at the origin
    char command;

    printf("Welcome to the RC Vehicle Simulation!\n");
    printf("Use 'w' to move forward, 's' to move backward, 'a' to turn left, 'd' to turn right.\n");
    printf("Press 'q' to quit the simulation.\n");

    while (1) {
        display_position(&rc_vehicle);
        command = getch(); // Get user input

        move_vehicle(&rc_vehicle, command); // Move the vehicle based on input
        sleep(1); // Sleep for a short time for better visual output
    }

    return 0;
}