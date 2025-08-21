//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: irregular
#include <stdio.h>
#include <unistd.h> // For sleep function
#include <stdlib.h> // For rand function
#include <time.h>   // For time function

#define MAX_STEPS 10
#define GRID_SIZE 5

typedef struct {
    int x;
    int y;
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = rand() % GRID_SIZE;
    robot->y = rand() % GRID_SIZE;
}

void displayPosition(Robot *robot) {
    printf("Current Position -> X: %d, Y: %d\n", robot->x, robot->y);
}

void moveRobot(Robot *robot, char direction) {
    switch (direction) {
        case 'U':
            if (robot->y > 0) robot->y--;
            break;
        case 'D':
            if (robot->y < GRID_SIZE - 1) robot->y++;
            break;
        case 'L':
            if (robot->x > 0) robot->x--;
            break;
        case 'R':
            if (robot->x < GRID_SIZE - 1) robot->x++;
            break;
        default:
            printf("Invalid Direction! Use U, D, L, R\n");
    }
}

char getRandomDirection() {
    int r = rand() % 4;
    switch (r) {
        case 0: return 'U';
        case 1: return 'D';
        case 2: return 'L';
        case 3: return 'R';
        default: return ' '; // This should never happen
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Robot myRobot;
    
    initializeRobot(&myRobot);
    
    printf("Initiating Robot Movement Control!\n");
    for (int i = 0; i < MAX_STEPS; i++) {
        displayPosition(&myRobot);
        char direction = getRandomDirection();
        printf("Moving: %c\n", direction);
        moveRobot(&myRobot, direction);
        sleep(1); // Pauses for a second
    }
    
    printf("Final Position -> X: %d, Y: %d\n", myRobot.x, myRobot.y);
    printf("Robot Movement Control Completed!\n");
    return 0;
}