//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define INITIAL_POSITION 0

typedef struct {
    int x;
    int y;
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = INITIAL_POSITION;
    robot->y = INITIAL_POSITION;
}

void displayGrid(Robot *robot) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot->y && j == robot->x) {
                printf("R ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void moveRobot(Robot *robot, char direction) {
    switch (direction) {
        case 'w': 
            if (robot->y > 0) robot->y--; 
            break;
        case 's': 
            if (robot->y < GRID_SIZE - 1) robot->y++; 
            break;
        case 'a': 
            if (robot->x > 0) robot->x--; 
            break;
        case 'd': 
            if (robot->x < GRID_SIZE - 1) robot->x++; 
            break;
        case 'r': 
            srand(time(NULL));
            robot->x = rand() % GRID_SIZE;
            robot->y = rand() % GRID_SIZE;
            break;
        default: 
            printf("Invalid Command: Use 'w', 'a', 's', 'd' for movement or 'r' for random.\n");
            break;
    }
}

int main() {
    Robot myRobot;
    char command;

    initializeRobot(&myRobot);

    printf("Welcome to the Robot Movement Simulator!\n");
    printf("Control your robot using the following commands:\n");
    printf("'w' - Up\n'a' - Left\n's' - Down\n'd' - Right\n'r' - Random Position\n'q' - Quit\n");

    do {
        printf("\nCurrent Position: X: %d, Y: %d\n", myRobot.x, myRobot.y);
        displayGrid(&myRobot);
        printf("Enter command: ");
        command = getchar();
        getchar();  // Consume the newline character

        moveRobot(&myRobot, command);

    } while (command != 'q');

    printf("Thanks for playing! Final Position: X: %d, Y: %d\n", myRobot.x, myRobot.y);
    return 0;
}