//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 5
#define MAX_MOVES 10

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    STAY
} Direction;

void printGrid(Position robot, Position target) {
    system("clear"); // Clears the terminal screen (Linux command)
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.x && j == robot.y) {
                printf("R "); // R for Robot
            } else if (i == target.x && j == target.y) {
                printf("T "); // T for Target
            } else {
                printf(". "); // Empty cell
            }
        }
        printf("\n");
    }
    printf("\n");
}

Direction getRandomDirection() {
    return rand() % 5; // Generates a random direction
}

void moveRobot(Position *robot, Direction dir) {
    switch (dir) {
        case UP:
            if (robot->x > 0) robot->x--;
            break;
        case DOWN:
            if (robot->x < GRID_SIZE - 1) robot->x++;
            break;
        case LEFT:
            if (robot->y > 0) robot->y--;
            break;
        case RIGHT:
            if (robot->y < GRID_SIZE - 1) robot->y++;
            break;
        case STAY:
        default:
            break;
    }
}

int hasReachedTarget(Position robot, Position target) {
    return robot.x == target.x && robot.y == target.y;
}

void braveRobotMovement(Position *robot, Position target) {
    for (int i = 0; i < MAX_MOVES; i++) {
        Direction dir = getRandomDirection();
        moveRobot(robot, dir);
        printGrid(*robot, target);
        
        if (hasReachedTarget(*robot, target)) {
            printf("Hooray! The robot has reached the target in %d moves!\n", i + 1);
            return;
        }
        usleep(300000); // Sleep for 300ms to visualize the movement
    }
    printf("The robot could not reach the target within %d moves. Better luck next time!\n", MAX_MOVES);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Position robot = {0, 0}; // Start position of the robot
    Position target = {rand() % GRID_SIZE, rand() % GRID_SIZE}; // Random target position

    printf("Robot will attempt to reach the target position (x: %d, y: %d)\n", target.x, target.y);
    printGrid(robot, target);
    
    braveRobotMovement(&robot, target);

    return 0;
}