//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_MOVES 20

typedef enum { UP, DOWN, LEFT, RIGHT } Direction;

typedef struct {
    int x, y;
} Robot;

void initializeRobot(Robot* robot) {
    robot->x = GRID_SIZE / 2; // start in the middle of the grid
    robot->y = GRID_SIZE / 2; // start in the middle of the grid
}

void printGrid(Robot* robot) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (robot->x == i && robot->y == j) {
                printf("R "); // R represents the Robot
            } else {
                printf(". "); // . represents the empty space
            }
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

Direction selectRandomDirection() {
    return rand() % 4;
}

void moveRobot(Robot* robot, Direction dir) {
    printf("Moving ");
    switch (dir) {
        case UP:
            if (isValidMove(robot->x - 1, robot->y)) {
                robot->x--;
                printf("UP\n");
            } else {
                printf("UP - Invalid Move\n");
            }
            break;
        case DOWN:
            if (isValidMove(robot->x + 1, robot->y)) {
                robot->x++;
                printf("DOWN\n");
            } else {
                printf("DOWN - Invalid Move\n");
            }
            break;
        case LEFT:
            if (isValidMove(robot->x, robot->y - 1)) {
                robot->y--;
                printf("LEFT\n");
            } else {
                printf("LEFT - Invalid Move\n");
            }
            break;
        case RIGHT:
            if (isValidMove(robot->x, robot->y + 1)) {
                robot->y++;
                printf("RIGHT\n");
            } else {
                printf("RIGHT - Invalid Move\n");
            }
            break;
    }
}

int main() {
    Robot* robot = (Robot*)malloc(sizeof(Robot));
    if (robot == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }
    
    initializeRobot(robot);
    srand(time(NULL)); // Seed the random number generator

    printf("Here comes the robot!\n");
    
    for (int i = 0; i < NUM_MOVES; i++) {
        printGrid(robot);
        Direction dir = selectRandomDirection();
        moveRobot(robot, dir);
        sleep(1); // Pause for a second between moves
    }

    // Final grid output
    printGrid(robot);
    printf("Robot has finished its journey!\n");
    
    free(robot);
    return EXIT_SUCCESS;
}