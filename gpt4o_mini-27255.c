//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 10

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

typedef struct {
    int x, y;
    Direction dir;
} Robot;

Robot robot;
bool running = true;

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.y && j == robot.x) {
                printf("R ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void *robot_control(void *arg) {
    while (running) {
        sleep(1);
        int random_move = rand() % 4; // Randomly decide direction to move

        switch (random_move) {
            case UP:
                if (robot.y > 0) robot.y--;
                break;
            case DOWN:
                if (robot.y < GRID_SIZE - 1) robot.y++;
                break;
            case LEFT:
                if (robot.x > 0) robot.x--;
                break;
            case RIGHT:
                if (robot.x < GRID_SIZE - 1) robot.x++;
                break;
        }

        print_grid();
    }
    return NULL;
}

void *user_input(void *arg) {
    char command;
    while (running) {
        printf("Enter 'q' to stop the robot: ");
        scanf(" %c", &command);
        if (command == 'q') {
            running = false;
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed random number generator
    robot.x = GRID_SIZE / 2; // Start in the middle of the grid
    robot.y = GRID_SIZE / 2;
    robot.dir = UP;

    printf("Starting Robot Movement Simulation...\n");
    print_grid();

    pthread_t control_thread, input_thread;

    // Create threads for control and input
    pthread_create(&control_thread, NULL, robot_control, NULL);
    pthread_create(&input_thread, NULL, user_input, NULL);

    // Wait for threads to finish
    pthread_join(control_thread, NULL);
    pthread_join(input_thread, NULL);

    printf("Robot has stopped moving. Final Position: (%d, %d)\n", robot.x, robot.y);
    return 0;
}