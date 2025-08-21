//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define GRID_SIZE 10
#define NUM_ROWS 6
#define NUM_COLS 6

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char direction; // 'N', 'S', 'E', 'W'
} Robot;

char grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

// Function to print the grid
void print_grid(Robot* robot) {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot->pos.x && j == robot->pos.y) {
                printf("R ");
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to move the robot
void* move_robot(void* arg) {
    Robot* robot = (Robot*)arg;
    while (1) {
        char command;
        printf("Enter move command (W/A/S/D) or Q to quit: ");
        scanf(" %c", &command);

        if (command == 'Q' || command == 'q') {
            printf("Exiting movement control.\n");
            break;
        }

        // Update direction based on command
        if (command == 'W' || command == 'w') {
            robot->direction = 'N';
            if (robot->pos.x > 0) {
                robot->pos.x--;
            }
        } else if (command == 'A' || command == 'a') {
            robot->direction = 'W';
            if (robot->pos.y > 0) {
                robot->pos.y--;
            }
        } else if (command == 'S' || command == 's') {
            robot->direction = 'S';
            if (robot->pos.x < GRID_SIZE - 1) {
                robot->pos.x++;
            }
        } else if (command == 'D' || command == 'd') {
            robot->direction = 'E';
            if (robot->pos.y < GRID_SIZE - 1) {
                robot->pos.y++;
            }
        } else {
            printf("Invalid command! Please use W/A/S/D to move or Q to quit.\n");
            continue;
        }

        print_grid(robot);
    }
    return NULL;
}

// Main function
int main() {
    Robot robot = {{2, 2}, 'N'};
    pthread_t robot_thread;

    initialize_grid();
    print_grid(&robot);

    // Create a thread for moving the robot
    if (pthread_create(&robot_thread, NULL, move_robot, (void*)&robot) != 0) {
        perror("Failed to create thread");
        return EXIT_FAILURE;
    }

    // Wait for the robot thread to finish
    pthread_join(robot_thread, NULL);

    printf("Robot has stopped moving.\n");
    return EXIT_SUCCESS;
}