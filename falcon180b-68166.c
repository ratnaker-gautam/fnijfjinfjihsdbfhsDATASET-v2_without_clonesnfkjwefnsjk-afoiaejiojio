//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of robots that can be controlled
#define MAX_ROBOTS 10

// Define the structure of a robot
typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Robot;

// Define the main function
int main() {
    // Initialize the robots
    Robot robots[MAX_ROBOTS];
    for (int i = 0; i < MAX_ROBOTS; i++) {
        robots[i].x = 0;
        robots[i].y = 0;
        robots[i].speed = 0;
        robots[i].direction = 0;
    }

    // Define the movement functions
    void move(Robot *robot) {
        int newX = robot->x + robot->speed * cos(robot->direction);
        int newY = robot->y + robot->speed * sin(robot->direction);
        robot->x = newX;
        robot->y = newY;
    }

    void turn(Robot *robot, int angle) {
        robot->direction += angle;
        if (robot->direction < 0) {
            robot->direction += 360;
        } else if (robot->direction > 360) {
            robot->direction -= 360;
        }
    }

    // Define the main control loop
    while (1) {
        // Read the user input
        int choice;
        printf("Enter your choice:\n");
        printf("1. Move forward\n");
        printf("2. Turn left\n");
        printf("3. Turn right\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        // Exit the program if the user chooses to exit
        if (choice == 4) {
            break;
        }

        // Get the robot index from the user
        int robotIndex;
        printf("Enter the robot index (0 to %d): ", MAX_ROBOTS - 1);
        scanf("%d", &robotIndex);

        // Check if the robot index is valid
        if (robotIndex < 0 || robotIndex >= MAX_ROBOTS) {
            printf("Invalid robot index.\n");
            continue;
        }

        // Get the movement parameters from the user
        int speed;
        int angle;
        printf("Enter the speed (0 to 100): ");
        scanf("%d", &speed);
        printf("Enter the turn angle (0 to 359): ");
        scanf("%d", &angle);

        // Apply the movement to the robot
        switch (choice) {
        case 1:
            move(&robots[robotIndex]);
            break;
        case 2:
            turn(&robots[robotIndex], angle);
            break;
        case 3:
            turn(&robots[robotIndex], -angle);
            break;
        default:
            printf("Invalid choice.\n");
        }
    }

    // Exit the program
    return 0;
}