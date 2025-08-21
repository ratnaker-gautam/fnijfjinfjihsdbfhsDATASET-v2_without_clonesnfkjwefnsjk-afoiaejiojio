//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

// Function to get character input without requiring the Enter key.
char getch() {
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0) perror ("tcsetattr()");
    old.c_lflag &= ~ICANON; 
    old.c_lflag &= ~ECHO; 
    tcsetattr(0, TCSANOW, &old);
    if (read(0, &buf, 1) < 0) perror ("read()");
    old.c_lflag |= ICANON; 
    old.c_lflag |= ECHO; 
    tcsetattr(0, TCSANOW, &old);
    return (buf);
}

// Function to control drone movement based on user input.
void controlDrone() {
    char command;
    printf("Welcome to the Drone Control System!\n");
    printf("Use the following keys to control your drone:\n");
    printf("  W - Move Up\n");
    printf("  S - Move Down\n");
    printf("  A - Move Left\n");
    printf("  D - Move Right\n");
    printf("  Q - Rotate Clockwise\n");
    printf("  E - Rotate Counterclockwise\n");
    printf("  X - Land\n");
    printf("  C - Take Off\n");
    printf("  H - Hover\n");
    printf("  Z - Exit\n");
    
    while(1) {
        command = getch();
        
        switch(command) {
            case 'W':
            case 'w':
                printf("Drone is moving UP!\n");
                break;
            case 'S':
            case 's':
                printf("Drone is moving DOWN!\n");
                break;
            case 'A':
            case 'a':
                printf("Drone is moving LEFT!\n");
                break;
            case 'D':
            case 'd':
                printf("Drone is moving RIGHT!\n");
                break;
            case 'Q':
            case 'q':
                printf("Drone is rotating CLOCKWISE!\n");
                break;
            case 'E':
            case 'e':
                printf("Drone is rotating COUNTERCLOCKWISE!\n");
                break;
            case 'X':
            case 'x':
                printf("Drone is LANDING!\n");
                break;
            case 'C':
            case 'c':
                printf("Drone is TAKING OFF!\n");
                break;
            case 'H':
            case 'h':
                printf("Drone is HOVERING in place!\n");
                break;
            case 'Z':
            case 'z':
                printf("Exiting Drone Control System... Goodbye!\n");
                exit(0);
            default:
                printf("Invalid command! Please use W, A, S, D, Q, E, X, C, H, or Z.\n");
        }
    }
}

int main() {
    // Start the drone control application.
    controlDrone();
    return 0;
}