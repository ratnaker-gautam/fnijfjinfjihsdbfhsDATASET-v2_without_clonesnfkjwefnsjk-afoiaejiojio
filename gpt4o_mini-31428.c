//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_MOVES 5

typedef struct {
    int x;
    int y;
} Robot;

void initialize_robot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
}

void display_map(Robot* robot) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == robot->y && j == robot->x) {
                printf("R ");  // R for Robot
            } else {
                printf(". ");  // . for empty space
            }
        }
        printf("\n");
    }
}

int move_robot(Robot* robot, int direction) {
    switch (direction) {
        case 0: // Move up
            if (robot->y > 0) {
                robot->y--;
                return 1;
            }
            break;
        case 1: // Move down
            if (robot->y < MAP_HEIGHT - 1) {
                robot->y++;
                return 1;
            }
            break;
        case 2: // Move left
            if (robot->x > 0) {
                robot->x--;
                return 1;
            }
            break;
        case 3: // Move right
            if (robot->x < MAP_WIDTH - 1) {
                robot->x++;
                return 1;
            }
            break;
        default:
            return 0;
    }
    return 0;
}

void perform_random_moves(Robot* robot) {
    srand(time(NULL)); // Seed for random number generation
    int moves = 0;
    while (moves < MAX_MOVES) {
        int direction = rand() % 4; // Random direction from 0 to 3
        if (move_robot(robot, direction)) {
            printf("Moved: ");
            switch (direction) {
                case 0: printf("Up\n"); break;
                case 1: printf("Down\n"); break;
                case 2: printf("Left\n"); break;
                case 3: printf("Right\n"); break;
            }
            display_map(robot);
            sleep(1); // Pause for visibility
        } else {
            printf("Can't move in that direction!\n");
        }
        moves++;
    }
    printf("Max moves reached! Current Position: (%d, %d)\n", robot->x, robot->y);
}

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nYou have canceled the robot adventure!\n");
        exit(0);
    }
}

int main() {
    Robot myRobot;
    
    // Register signal handler for graceful exit
    signal(SIGINT, signal_handler);
    
    initialize_robot(&myRobot);
    printf("Robot initialized at (%d, %d)\n", myRobot.x, myRobot.y);
    display_map(&myRobot);
    
    perform_random_moves(&myRobot);

    printf("Final Position: (%d, %d)\n", myRobot.x, myRobot.y);
    printf("Thank you for joining the robot journey!\n");
    return 0;
}