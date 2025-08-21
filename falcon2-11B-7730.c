//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: lively
#include <stdio.h>

int main() {
    // Declare variables for robot's position
    int x = 0;
    int y = 0;
    int direction = 1;  // 1 for forward, -1 for backward
    
    // Declare variables for movement commands
    int moveForward = 1;
    int moveBackward = -1;
    int turnLeft = -1;
    int turnRight = 1;
    
    // Main loop for robot movement
    while (1) {
        // Get input from user
        printf("Enter movement command (F/B/L/R): ");
        int command = getchar();
        
        // Process input
        switch (command) {
            case 'F':
                printf("Moving forward...\n");
                x += moveForward;
                break;
            case 'B':
                printf("Moving backward...\n");
                x -= moveBackward;
                break;
            case 'L':
                printf("Turning left...\n");
                y += turnLeft;
                break;
            case 'R':
                printf("Turning right...\n");
                y -= turnRight;
                break;
            default:
                printf("Invalid command!\n");
                break;
        }
        
        // Check if robot has reached end of movement area
        if (x >= 10 || x <= -10 || y >= 10 || y <= -10) {
            printf("Robot has reached the end of movement area!\n");
            break;
        }
    }
    
    return 0;
}