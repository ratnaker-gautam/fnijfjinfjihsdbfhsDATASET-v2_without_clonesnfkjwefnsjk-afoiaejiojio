//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

// Function to get a character from stdin without waiting for Enter
int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

// Function to simulate the remote control vehicle
void simulate_vehicle() {
    char command;
    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Control your vehicle with the following keys:\n");
    printf("  'w' - Move Forward\n");
    printf("  's' - Move Backward\n");
    printf("  'a' - Turn Left\n");
    printf("  'd' - Turn Right\n");
    printf("  'q' - Quit\n");
    printf("\nStarting vehicle simulation...\n");

    while (1) {
        command = getch();
        
        switch (command) {
            case 'w':
                printf("Vehicle is moving forward.\n");
                break;
            case 's':
                printf("Vehicle is moving backward.\n");
                break;
            case 'a':
                printf("Vehicle is turning left.\n");
                break;
            case 'd':
                printf("Vehicle is turning right.\n");
                break;
            case 'q':
                printf("Exiting simulation.\n");
                return;
            default:
                printf("Invalid command. Please use 'w', 's', 'a', 'd', or 'q'.\n");
                break;
        }
        
        usleep(500000); // Simulate delay for the vehicle's response time
    }
}

int main() {
    simulate_vehicle();
    return 0;
}