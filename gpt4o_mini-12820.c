//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: safe
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP,
    QUIT
} Command;

Position robot_position;

void initialize_robot() {
    robot_position.x = 0;
    robot_position.y = 0;
    printf("Robot initialized at position (%d, %d)\n", robot_position.x, robot_position.y);
}

void move_forward() {
    robot_position.y += 1;
    printf("Moving Forward to (%d, %d)\n", robot_position.x, robot_position.y);
}

void move_backward() {
    robot_position.y -= 1;
    printf("Moving Backward to (%d, %d)\n", robot_position.x, robot_position.y);
}

void move_left() {
    robot_position.x -= 1;
    printf("Moving Left to (%d, %d)\n", robot_position.x, robot_position.y);
}

void move_right() {
    robot_position.x += 1;
    printf("Moving Right to (%d, %d)\n", robot_position.x, robot_position.y);
}

void stop() {
    printf("Robot stopped at position (%d, %d)\n", robot_position.x, robot_position.y);
}

void signal_handler(int sig) {
    if (sig == SIGINT) {
        printf("\nExiting gracefully...\n");
        exit(0);
    }
}

Command get_command() {
    char input[10];
    printf("Enter command (forward, backward, left, right, stop, quit): ");
    fgets(input, sizeof(input), stdin);
    
    if (strcmp(input, "forward\n") == 0) {
        return FORWARD;
    } else if (strcmp(input, "backward\n") == 0) {
        return BACKWARD;
    } else if (strcmp(input, "left\n") == 0) {
        return LEFT;
    } else if (strcmp(input, "right\n") == 0) {
        return RIGHT;
    } else if (strcmp(input, "stop\n") == 0) {
        return STOP;
    } else if (strcmp(input, "quit\n") == 0) {
        return QUIT;
    } else {
        printf("Invalid command.\n");
        return STOP;
    }
}

int main() {
    signal(SIGINT, signal_handler);

    initialize_robot();
    
    while (1) {
        Command command = get_command();
        
        switch (command) {
            case FORWARD:
                move_forward();
                break;
            case BACKWARD:
                move_backward();
                break;
            case LEFT:
                move_left();
                break;
            case RIGHT:
                move_right();
                break;
            case STOP:
                stop();
                break;
            case QUIT:
                stop();
                printf("Exiting program.\n");
                return 0;
        }

        // Simulating some processing delay
        usleep(500000);
    }
    
    return 0;
}