//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Define robot control states
typedef enum {
    IDLE,
    MOVING_FORWARD,
    MOVING_BACKWARD,
    TURNING_LEFT,
    TURNING_RIGHT,
    STOPPED
} RobotState;

// Global variables
RobotState currentState = IDLE;

// Function to simulate robot movement
void moveRobot(RobotState state) {
    switch(state) {
        case MOVING_FORWARD:
            printf("Robot is moving forward.\n");
            break;
        case MOVING_BACKWARD:
            printf("Robot is moving backward.\n");
            break;
        case TURNING_LEFT:
            printf("Robot is turning left.\n");
            break;
        case TURNING_RIGHT:
            printf("Robot is turning right.\n");
            break;
        case STOPPED:
            printf("Robot has stopped.\n");
            break;
        case IDLE:
        default:
            printf("Robot is idle.\n");
            break;
    }
}

// Signal handler for stopping the robot
void signalHandler(int signum) {
    currentState = STOPPED;
    moveRobot(currentState);
    exit(0);
}

// Function to change robot state based on user input
void controlRobot() {
    char command;
    printf("Control the robot: (w: forward, s: backward, a: left, d: right, q: quit)\n");
    
    while (1) {
        command = getchar();
        
        switch(command) {
            case 'w':
                currentState = MOVING_FORWARD;
                break;
            case 's':
                currentState = MOVING_BACKWARD;
                break;
            case 'a':
                currentState = TURNING_LEFT;
                break;
            case 'd':
                currentState = TURNING_RIGHT;
                break;
            case 'q':
                signalHandler(0);  // simulate a signal to quit
                break;
            default:
                currentState = IDLE;
                break;
        }
        
        moveRobot(currentState);
        sleep(1);  // Simulate time taken for movement
        fflush(stdin);  // Clean buffer for next input
    }
}

int main() {
    // Setup signal handling for termination
    signal(SIGINT, signalHandler);
    
    // Start robot control
    controlRobot();
    
    return 0;
}