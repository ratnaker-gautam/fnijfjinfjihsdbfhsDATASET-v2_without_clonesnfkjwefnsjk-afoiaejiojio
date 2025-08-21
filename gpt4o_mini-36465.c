//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define GRID_SIZE 10
#define MAX_OBSTACLES 5
#define CHAR_ROBOT 'R'
#define CHAR_OBSTACLE 'X'
#define CHAR_EMPTY '.'
#define NUM_COMMANDS 7

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    char grid[GRID_SIZE][GRID_SIZE];
} Robot;

void initializeGrid(Robot *robot) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            robot->grid[i][j] = CHAR_EMPTY;
        }
    }
    robot->position.x = GRID_SIZE / 2;
    robot->position.y = GRID_SIZE / 2;
    robot->grid[robot->position.x][robot->position.y] = CHAR_ROBOT;
}

void placeObstacles(Robot *robot) {
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (robot->grid[x][y] == CHAR_EMPTY) {
            robot->grid[x][y] = CHAR_OBSTACLE;
        }
    }
}

void displayGrid(Robot *robot) {
    system("clear"); // Clear the console screen
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", robot->grid[i][j]);
        }
        printf("\n");
    }
    printf("Robot Position: (%d, %d)\n", robot->position.x, robot->position.y);
}

void moveRobot(Robot *robot, int newX, int newY) {
    if (newX < 0 || newX >= GRID_SIZE || newY < 0 || newY >= GRID_SIZE) {
        printf("Move out of bounds! Please try again.\n");
    } else if (robot->grid[newX][newY] == CHAR_OBSTACLE) {
        printf("Obstacle detected! Cannot move there!\n");
    } else {
        robot->grid[robot->position.x][robot->position.y] = CHAR_EMPTY;
        robot->position.x = newX;
        robot->position.y = newY;
        robot->grid[robot->position.x][robot->position.y] = CHAR_ROBOT;
    }
}

int main() {
    Robot robot;
    srand(time(NULL));
    initializeGrid(&robot);
    placeObstacles(&robot);

    char commands[NUM_COMMANDS] = {'W', 'A', 'S', 'D', 'Q', 'E', 'P'};
    displayGrid(&robot);

    while (1) {
        printf("Enter command (W=A, A=D, S=D, D=D, Q=Quit): ");
        char command;
        scanf(" %c", &command);

        switch (command) {
            case 'W':
                moveRobot(&robot, robot.position.x - 1, robot.position.y);
                break;
            case 'S':
                moveRobot(&robot, robot.position.x + 1, robot.position.y);
                break;
            case 'A':
                moveRobot(&robot, robot.position.x, robot.position.y - 1);
                break;
            case 'D':
                moveRobot(&robot, robot.position.x, robot.position.y + 1);
                break;
            case 'Q':
                printf("Quitting the program.\n");
                exit(0);
                break;
            case 'E':
                printf("Emergency stop activated!\n");
                exit(0);
                break;
            case 'P':
                printf("Current position: (%d, %d)\n", robot.position.x, robot.position.y);
                continue; 
            default:
                printf("Invalid command! Please use W, A, S, D, Q, E or P.\n");
                continue; 
        }
        displayGrid(&robot);
    }
    
    return 0;
}