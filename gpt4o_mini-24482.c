//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For usleep
#include <time.h>

#define MAX_MOVEMENTS 10
#define RANDOM_THRESHOLD 5

// Function Prototypes
void moveForward(int steps);
void turnLeft(int angle);
void turnRight(int angle);
void backtrack(int steps);
int checkObstacle();
void handleShock();

typedef struct {
    int position;   // Robot's position (in a simplified manner)
    int angle;      // Robot's direction angle
} Robot;

Robot robot = {0, 0};

int main() {
    srand(time(NULL)); // Initialize random seed

    while (1) {
        printf("Robot's Current Position: %d, Angle: %d degrees\n", robot.position, robot.angle);
        
        int action = rand() % RANDOM_THRESHOLD; // Random action selection
        int stepCount = rand() % 6 + 1; // Move randomly between 1 to 6 steps

        switch(action) {
            case 0:
                printf("Proceeding forward... \n");
                moveForward(stepCount);
                break;
            case 1:
                printf("Turning left... \n");
                turnLeft(90);
                break;
            case 2:
                printf("Turning right... \n");
                turnRight(90);
                break;
            case 3:
                printf("Backtracking... \n");
                backtrack(stepCount);
                break;
            case 4:
                printf("Checking for obstacles... \n");
                if (checkObstacle()) {
                    printf("Obstacle detected! Reacting...\n");
                    handleShock();
                } else {
                    printf("No obstacles detected. Continuing...\n");
                }
                break;
            default:
                printf("Robot is undecided... moving in circles!\n");
                turnLeft(360);
                break;
        }
        printf("\n");
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}

void moveForward(int steps) {
    robot.position += steps;
    printf("Moved forward %d steps. New Position: %d\n", steps, robot.position);
}

void turnLeft(int angle) {
    robot.angle = (robot.angle - angle + 360) % 360; // Normalize angle
    printf("Turned left by %d degrees. New Angle: %d degrees\n", angle, robot.angle);
}

void turnRight(int angle) {
    robot.angle = (robot.angle + angle) % 360; // Normalize angle
    printf("Turned right by %d degrees. New Angle: %d degrees\n", angle, robot.angle);
}

void backtrack(int steps) {
    robot.position -= steps;
    printf("Backtracked %d steps. New Position: %d\n", steps, robot.position);
}

int checkObstacle() {
    // Randomly simulate an obstacle detection
    return rand() % 2; // 50% chance
}

void handleShock() {
    printf("WHAT?! An unexpected obstacle?! Reacting with caution!\n");
    usleep(3000000); // Pause for 3 seconds as a shocked reaction
    printf("Retracing path and halting movement!\n");
    backtrack(1); // Backtrack a small step after shocking event
    printf("Backtracked 1 step. Position: %d, Angle: %d degrees\n", robot.position, robot.angle);
}