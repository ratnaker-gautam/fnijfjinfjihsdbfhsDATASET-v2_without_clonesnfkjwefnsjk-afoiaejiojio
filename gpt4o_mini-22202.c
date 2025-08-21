//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

#define GRID_SIZE 10
#define COMMAND_BUFFER_SIZE 100

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    pthread_mutex_t lock;
} Robot;

void initializeRobot(Robot* robot) {
    robot->pos.x = 0;
    robot->pos.y = 0;
    pthread_mutex_init(&(robot->lock), NULL);
}

void displayGrid(Robot* robot) {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot->pos.y && j == robot->pos.x) {
                printf("R "); // R represents the Robot
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void moveRobot(Robot* robot, int dx, int dy) {
    pthread_mutex_lock(&(robot->lock));
    robot->pos.x += dx;
    robot->pos.y += dy;

    // Bound checking
    if (robot->pos.x < 0) robot->pos.x = 0;
    if (robot->pos.x >= GRID_SIZE) robot->pos.x = GRID_SIZE - 1;
    if (robot->pos.y < 0) robot->pos.y = 0;
    if (robot->pos.y >= GRID_SIZE) robot->pos.y = GRID_SIZE - 1;

    pthread_mutex_unlock(&(robot->lock));
}

void* commandListener(void* arg) {
    Robot* robot = (Robot*)arg;
    char command[COMMAND_BUFFER_SIZE];

    while (1) {
        printf("Enter command (up, down, left, right or exit): ");
        fgets(command, COMMAND_BUFFER_SIZE, stdin);
        strtok(command, "\n"); // Remove newline character

        if (strcmp(command, "up") == 0) {
            moveRobot(robot, 0, -1);
        } else if (strcmp(command, "down") == 0) {
            moveRobot(robot, 0, 1);
        } else if (strcmp(command, "left") == 0) {
            moveRobot(robot, -1, 0);
        } else if (strcmp(command, "right") == 0) {
            moveRobot(robot, 1, 0);
        } else if (strcmp(command, "exit") == 0) {
            pthread_exit(NULL);
        } else {
            printf("Invalid command!\n");
        }
        displayGrid(robot);
    }
    return NULL;
}

int main() {
    Robot robot;
    initializeRobot(&robot);

    pthread_t listenerThread;
    if (pthread_create(&listenerThread, NULL, commandListener, &robot) != 0) {
        fprintf(stderr, "Error creating thread\n");
        return EXIT_FAILURE;
    }

    // Keep the main thread alive while listening for commands
    pthread_join(listenerThread, NULL);

    // Cleanup
    pthread_mutex_destroy(&(robot.lock));
    return EXIT_SUCCESS;
}