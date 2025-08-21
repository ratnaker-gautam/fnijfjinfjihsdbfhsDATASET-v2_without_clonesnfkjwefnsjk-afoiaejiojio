//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROOM_SIZE 10
#define MAX_STEPS 50

typedef struct {
    int x;
    int y;
} Robot;

void displayRoom(Robot *robot) {
    printf("\nCurrent Room Layout:\n");
    for (int i = 0; i < ROOM_SIZE; i++) {
        for (int j = 0; j < ROOM_SIZE; j++) {
            if (i == robot->x && j == robot->y) {
                printf("[R] "); // R for Robot
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

void moveRobot(Robot *robot) {
    int direction = rand() % 4; // 0: Up, 1: Down, 2: Left, 3: Right
    switch (direction) {
        case 0: // Up
            if (robot->x > 0) {
                robot->x--;
            } else {
                printf("Robot tried to move up and hit the ceiling! Ouch!\n");
            }
            break;
        case 1: // Down
            if (robot->x < ROOM_SIZE - 1) {
                robot->x++;
            } else {
                printf("Robot tried to move down and fell to the floor! Oopsie!\n");
            }
            break;
        case 2: // Left
            if (robot->y > 0) {
                robot->y--;
            } else {
                printf("Robot tried to move left and bumped into the wall! Whoops!\n");
            }
            break;
        case 3: // Right
            if (robot->y < ROOM_SIZE - 1) {
                robot->y++;
            } else {
                printf("Robot tried to move right but hit a door! Not again!\n");
            }
            break;
        default:
            printf("Invalid move! What was I thinking?!\n");
    }
}

void performRobotDance(Robot *robot) {
    printf("Robot is going to break it down! Get ready to rumble!\n");
    for (int i = 0; i < 5; i++) {
        printf("Robot moves in a funky way!\n");
        for (int j = 0; j < 3; j++) {
            moveRobot(robot);
            displayRoom(robot);
            sleep(1);
        }
    }
    printf("Alright, the robot dance is complete! Phew!\n");
}

int main() {
    srand(time(NULL));
    Robot robot = {ROOM_SIZE / 2, ROOM_SIZE / 2}; // Start in the middle of the room
    int steps = 0;

    printf("Welcome to Runaway Robot Adventure!\n");
    printf("Our Robot Buddy is lost in a %dx%d room.\n", ROOM_SIZE, ROOM_SIZE);
    
    displayRoom(&robot);

    while (steps < MAX_STEPS) {
        moveRobot(&robot);
        displayRoom(&robot);
        steps++;
        sleep(1);
        
        if (rand() % 5 == 0) { // Random chance of dance
            performRobotDance(&robot);
        }
    }

    printf("After %d steps, our Robot Buddy is tired and will now rest...\n", steps);
    printf("Goodbye from the Runaway Robot Adventure! Until next time!\n");

    return 0;
}