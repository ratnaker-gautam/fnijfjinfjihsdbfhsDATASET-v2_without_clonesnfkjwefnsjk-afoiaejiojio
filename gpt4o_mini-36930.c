//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define COMMAND_EXIT "exit"
#define COMMAND_MOVE_FORWARD "move forward"
#define COMMAND_MOVE_BACKWARD "move backward"
#define COMMAND_ROTATE_LEFT "rotate left"
#define COMMAND_ROTATE_RIGHT "rotate right"

// Define the robot struct with its properties
typedef struct {
    int x;
    int y;
    int orientation; // 0: North, 1: East, 2: South, 3: West
} Robot;

// Function declarations
void *robot_movement_control(void *arg);
void move_forward(Robot *robot);
void move_backward(Robot *robot);
void rotate_left(Robot *robot);
void rotate_right(Robot *robot);
void display_position(const Robot *robot);

int main() {
    pthread_t movement_thread;
    Robot robot = {0, 0, 0}; // Initialize position (0, 0) facing North
    
    // Create a thread for controlling robot movement
    if (pthread_create(&movement_thread, NULL, robot_movement_control, (void *)&robot) != 0) {
        perror("Failed to create thread");
        return 1;
    }
    
    // Wait for the movement thread to finish
    pthread_join(movement_thread, NULL);
    return 0;
}

void *robot_movement_control(void *arg) {
    Robot *robot = (Robot *)arg;
    char command[MAX_COMMAND_LENGTH];

    printf("Robot is ready for commands! Type 'exit' to stop.\n");
    
    while (1) {
        printf("Enter command: ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            // Remove newline character from the command
            command[strcspn(command, "\n")] = 0;

            if (strcmp(command, COMMAND_EXIT) == 0) {
                printf("Shutting down the robot.\n");
                break;
            } else if (strcmp(command, COMMAND_MOVE_FORWARD) == 0) {
                move_forward(robot);
            } else if (strcmp(command, COMMAND_MOVE_BACKWARD) == 0) {
                move_backward(robot);
            } else if (strcmp(command, COMMAND_ROTATE_LEFT) == 0) {
                rotate_left(robot);
            } else if (strcmp(command, COMMAND_ROTATE_RIGHT) == 0) {
                rotate_right(robot);
            } else {
                printf("Invalid command. Try again.\n");
            }
            display_position(robot);
        }
    }
    return NULL;
}

void move_forward(Robot *robot) {
    if (robot->orientation == 0) {
        robot->y++;
    } else if (robot->orientation == 1) {
        robot->x++;
    } else if (robot->orientation == 2) {
        robot->y--;
    } else if (robot->orientation == 3) {
        robot->x--;
    }
    printf("Moving forward to (%d, %d)\n", robot->x, robot->y);
}

void move_backward(Robot *robot) {
    if (robot->orientation == 0) {
        robot->y--;
    } else if (robot->orientation == 1) {
        robot->x--;
    } else if (robot->orientation == 2) {
        robot->y++;
    } else if (robot->orientation == 3) {
        robot->x++;
    }
    printf("Moving backward to (%d, %d)\n", robot->x, robot->y);
}

void rotate_left(Robot *robot) {
    robot->orientation = (robot->orientation + 3) % 4; // Rotate left
    printf("Rotating left. Now facing direction %d\n", robot->orientation);
}

void rotate_right(Robot *robot) {
    robot->orientation = (robot->orientation + 1) % 4; // Rotate right
    printf("Rotating right. Now facing direction %d\n", robot->orientation);
}

void display_position(const Robot *robot) {
    printf("Current position: (%d, %d) facing direction %d\n", robot->x, robot->y, robot->orientation);
}