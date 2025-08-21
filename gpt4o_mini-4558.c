//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define robot movement commands
#define MOVE_FORWARD 1
#define MOVE_BACKWARD 2
#define TURN_LEFT 3
#define TURN_RIGHT 4
#define STOP 0

// Robot structure representing its state
typedef struct {
    int x;
    int y;
    int direction; // 0: North, 1: East, 2: South, 3: West
} Robot;

// Function to initialize the robot
void initialize_robot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    robot->direction = 0; // Start facing North
    printf("🤖 Robot initialized at position (%d, %d) facing North!\n", robot->x, robot->y);
}

// Function to print the current position and direction of the robot
void print_position(Robot *robot) {
    const char *directions[] = {"North", "East", "South", "West"};
    printf("🌟 I am now at (%d, %d) facing %s!\n", robot->x, robot->y, directions[robot->direction]);
}

// Function to move the robot based on a command
void move_robot(Robot *robot, int command) {
    switch (command) {
        case MOVE_FORWARD:
            if (robot->direction == 0) robot->y++;
            else if (robot->direction == 1) robot->x++;
            else if (robot->direction == 2) robot->y--;
            else if (robot->direction == 3) robot->x--;
            printf("✨ Moving forward!\n");
            break;
        case MOVE_BACKWARD:
            if (robot->direction == 0) robot->y--;
            else if (robot->direction == 1) robot->x--;
            else if (robot->direction == 2) robot->y++;
            else if (robot->direction == 3) robot->x++;
            printf("🚶‍♂️ Moving backward!\n");
            break;
        case TURN_LEFT:
            robot->direction = (robot->direction + 3) % 4; // Turn left
            printf("↪️ Turning left!\n");
            break;
        case TURN_RIGHT:
            robot->direction = (robot->direction + 1) % 4; // Turn right
            printf("↩️ Turning right!\n");
            break;
        case STOP:
            printf("✋ Stopping movement!\n");
            return;
        default:
            printf("❌ Unknown command!\n");
            return;
    }
    print_position(robot);
}

// Function to simulate a joyful dance
void joyful_dance(Robot *robot) {
    printf("💃 Let's have a little dance!\n");
    for (int i = 0; i < 5; i++) {
        move_robot(robot, TURN_RIGHT);
        move_robot(robot, MOVE_FORWARD);
        move_robot(robot, TURN_LEFT);
        move_robot(robot, MOVE_BACKWARD);
    }
}

// Main function to run the robot program
int main() {
    Robot robot;
    initialize_robot(&robot);
    
    printf("🎉 Let's move and groove with our robot! 🎉\n");

    // Sequence of commands to move the robot
    move_robot(&robot, MOVE_FORWARD);
    sleep(1);
    move_robot(&robot, MOVE_FORWARD);
    sleep(1);
    move_robot(&robot, TURN_RIGHT);
    sleep(1);
    move_robot(&robot, MOVE_FORWARD);
    sleep(1);
    move_robot(&robot, TURN_LEFT);
    sleep(1);
    move_robot(&robot, MOVE_BACKWARD);
    sleep(1);
    move_robot(&robot, STOP);

    // Engage joyful dance
    joyful_dance(&robot);

    printf("🎈 Thank you for joining the fun! Goodbye! 🎈\n");
    return 0;
}