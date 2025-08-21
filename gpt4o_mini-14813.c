//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 10
#define MAX_MOVES 50

typedef enum {UP, DOWN, LEFT, RIGHT} Direction;

typedef struct {
    int x;
    int y;
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = GRID_SIZE / 2;
    robot->y = GRID_SIZE / 2;
}

void printGrid(Robot *robot) {
    system("clear");
    
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            if (row == robot->y && col == robot->x) {
                printf("R ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void moveRobot(Robot *robot, Direction direction) {
    switch (direction) {
        case UP:
            if (robot->y > 0) robot->y--;
            break;
        case DOWN:
            if (robot->y < GRID_SIZE - 1) robot->y++;
            break;
        case LEFT:
            if (robot->x > 0) robot->x--;
            break;
        case RIGHT:
            if (robot->x < GRID_SIZE - 1) robot->x++;
            break;
    }
}

Direction generateRandomDirection() {
    return rand() % 4;
}

void performMoves(Robot *robot) {
    for (int i = 0; i < MAX_MOVES; i++) {
        printGrid(robot);
        Direction dir = generateRandomDirection();
        moveRobot(robot, dir);
        usleep(500000); // sleep for 0.5 second
    }
}

int main() {
    srand(time(NULL));
    
    Robot myRobot;
    initializeRobot(&myRobot);
    
    printf("Robot Movement Simulator\n");
    printf("Press Ctrl+C to stop the simulation.\n");
    
    performMoves(&myRobot);
    
    printf("Simulation finished.\n");
    return 0;
}