//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Define robot movement directions
typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP,
    INVALID
} Direction;

// Function to convert string input to Direction enum
Direction get_direction(const char* input) {
    if (strcmp(input, "forward") == 0) {
        return FORWARD;
    } 
    else if (strcmp(input, "backward") == 0) {
        return BACKWARD;
    } 
    else if (strcmp(input, "left") == 0) {
        return LEFT;
    } 
    else if (strcmp(input, "right") == 0) {
        return RIGHT;
    } 
    else if (strcmp(input, "stop") == 0) {
        return STOP;
    } 
    else {
        return INVALID;
    }
}

// Function to control robot movements
void move_robot(Direction dir) {
    switch (dir) {
        case FORWARD:
            printf("Robot is moving forward.\n");
            break;
        case BACKWARD:
            printf("Robot is moving backward.\n");
            break;
        case LEFT:
            printf("Robot is turning left.\n");
            break;
        case RIGHT:
            printf("Robot is turning right.\n");
            break;
        case STOP:
            printf("Robot has stopped.\n");
            break;
        case INVALID:
            printf("Invalid command! Please enter a valid direction.\n");
            break;
        default:
            break;
    }
}

// Function to simulate obstacle detection
int detect_obstacle() {
    return rand() % 2; // Randomly return 0 (no obstacle) or 1 (obstacle detected)
}

// Main control loop
int main() {
    srand(time(NULL)); // Seed for random number generation
    char input[20];
    Direction dir = STOP;

    printf("Robot Movement Control System\n");
    printf("Commands: forward, backward, left, right, stop\n");
    
    // Continuous control loop
    while (1) {
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }
        
        dir = get_direction(input);
        
        if (dir == STOP) {
            move_robot(STOP);
            break; // Exit loop on stop command
        }
        
        if (detect_obstacle()) {
            printf("Obstacle detected! Stopping robot.\n");
            move_robot(STOP);
            continue;
        }
        
        move_robot(dir);
        
        // Simulate robot movement delay
        sleep(1);
    }
    
    printf("Robot control session ended.\n");
    return 0;
}