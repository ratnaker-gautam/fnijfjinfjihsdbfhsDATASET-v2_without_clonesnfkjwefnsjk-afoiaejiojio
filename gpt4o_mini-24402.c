//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_POSITION 100
#define MIN_POSITION 0
#define FORWARD 1
#define BACKWARD -1
#define STOP 0

typedef struct Robot {
    int position;
    int speed;
    int direction;
} Robot;

void initialize_robot(Robot *robot) {
    robot->position = 0;
    robot->speed = 1;
    robot->direction = STOP;
}

void move_robot(Robot *robot) {
    if (robot->direction == FORWARD) {
        robot->position += robot->speed;
        if (robot->position > MAX_POSITION) {
            robot->position = MAX_POSITION;
        }
    } else if (robot->direction == BACKWARD) {
        robot->position -= robot->speed;
        if (robot->position < MIN_POSITION) {
            robot->position = MIN_POSITION;
        }
    }
    printf("Current Position: %d\n", robot->position);
}

void set_speed(Robot *robot, int speed) {
    if (speed > 0) {
        robot->speed = speed;
    } else {
        printf("Speed must be positive.\n");
    }
}

void change_direction(Robot *robot, int direction) {
    if (direction == FORWARD || direction == BACKWARD || direction == STOP) {
        robot->direction = direction;
    } else {
        printf("Invalid direction.\n");
    }
}

void get_user_input(Robot *robot) {
    char command;
    while (1) {
        printf("Enter command (w: Forward, s: Backward, x: Stop, +: Increase Speed, -: Decrease Speed, q: Quit): ");
        command = getchar();
        getchar();  // Consume the newline character

        if (command == 'w') {
            change_direction(robot, FORWARD);
        } else if (command == 's') {
            change_direction(robot, BACKWARD);
        } else if (command == 'x') {
            change_direction(robot, STOP);
        } else if (command == '+') {
            set_speed(robot, robot->speed + 1);
        } else if (command == '-') {
            set_speed(robot, robot->speed - 1);
        } else if (command == 'q') {
            printf("Exiting the program.\n");
            exit(0);
        } else {
            printf("Invalid command.\n");
        }
        move_robot(robot);
        usleep(500000); // Sleep for 500ms to simulate movement duration
    }
}

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nTerminated by user.\n");
        exit(0);
    }
}

int main() {
    Robot robot;
    initialize_robot(&robot);
    signal(SIGINT, signal_handler);  // Catch Ctrl+C to exit gracefully

    printf("Robot Movement Control System\n");
    printf("================================\n");

    get_user_input(&robot);

    return 0;
}