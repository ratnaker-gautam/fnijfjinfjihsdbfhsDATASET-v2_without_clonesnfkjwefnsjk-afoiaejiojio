//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

typedef struct {
    int x;
    int y;
    char direction; // 'N', 'E', 'S', 'W'
} Vehicle;

// Function to set terminal to raw mode for capturing single key presses
void setRawMode() {
    struct termios raw;
    tcgetattr(0, &raw);
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSAFLUSH, &raw);
}

// Function to restore terminal settings
void resetTermios(struct termios *original) {
    tcsetattr(0, TCSANOW, original);
}

// Function to get the current key pressed
int getch() {
    int c;
    c = getchar();
    return c;
}

// Function to initialize the vehicle
void initVehicle(Vehicle *v) {
    v->x = 0;  // Starting X position
    v->y = 0;  // Starting Y position
    v->direction = 'N'; // Default facing North
}

// Function to display vehicle status
void displayStatus(Vehicle *v) {
    printf("Vehicle Position: (%d, %d), Facing: %c\n", v->x, v->y, v->direction);
}

// Function to move the vehicle
void moveVehicle(Vehicle *v, char command) {
    switch (command) {
        case 'w': // Move forward
            if (v->direction == 'N') v->y++;
            else if (v->direction == 'E') v->x++;
            else if (v->direction == 'S') v->y--;
            else if (v->direction == 'W') v->x--;
            break;
        case 's': // Move backward
            if (v->direction == 'N') v->y--;
            else if (v->direction == 'E') v->x--;
            else if (v->direction == 'S') v->y++;
            else if (v->direction == 'W') v->x++;
            break;
        case 'a': // Turn left
            if (v->direction == 'N') v->direction = 'W';
            else if (v->direction == 'E') v->direction = 'N';
            else if (v->direction == 'S') v->direction = 'E';
            else if (v->direction == 'W') v->direction = 'S';
            break;
        case 'd': // Turn right
            if (v->direction == 'N') v->direction = 'E';
            else if (v->direction == 'E') v->direction = 'S';
            else if (v->direction == 'S') v->direction = 'W';
            else if (v->direction == 'W') v->direction = 'N';
            break;
        default:
            printf("Invalid command!\n");
            break;
    }
}

int main() {
    Vehicle vehicle;
    struct termios original;

    // Store the original terminal settings
    tcgetattr(0, &original);
    setRawMode(); // Set terminal to raw mode

    initVehicle(&vehicle);
    displayStatus(&vehicle);
    
    printf("Control the vehicle with the following keys:\n");
    printf("W: Forward, S: Backward, A: Turn Left, D: Turn Right, Q: Quit\n");

    char command;
    while (1) {
        command = getch(); // Get command
        if (command == 'q') {
            break; // Exit on 'q'
        }

        moveVehicle(&vehicle, command);
        displayStatus(&vehicle); // Update vehicle status on the screen
        usleep(100000); // Sleep for a short period to simulate action delay
    }

    resetTermios(&original); // Restore original terminal settings
    printf("Exiting the vehicle simulation. Goodbye!\n");
    return 0;
}