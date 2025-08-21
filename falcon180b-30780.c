//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROBOTS 10
#define MAX_COMMANDS 10

// Define the structure of a robot
typedef struct {
    char name[50];
    int x, y;
    int direction;
} Robot;

// Define the structure of a command
typedef struct {
    char action[50];
    int robot_index;
} Command;

// Initialize the robots
Robot robots[MAX_ROBOTS];
int num_robots = 0;

// Initialize the commands
Command commands[MAX_COMMANDS];
int num_commands = 0;

// Function to add a robot
void add_robot(char* name, int x, int y, int direction) {
    if (num_robots >= MAX_ROBOTS) {
        printf("Error: Too many robots!\n");
        return;
    }
    strcpy(robots[num_robots].name, name);
    robots[num_robots].x = x;
    robots[num_robots].y = y;
    robots[num_robots].direction = direction;
    num_robots++;
}

// Function to add a command
void add_command(char* action, int robot_index) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Too many commands!\n");
        return;
    }
    strcpy(commands[num_commands].action, action);
    commands[num_commands].robot_index = robot_index;
    num_commands++;
}

// Function to execute a command
void execute_command(Command* command) {
    Robot* robot = &robots[command->robot_index];
    if (strcmp(command->action, "move") == 0) {
        printf("Robot %s is moving...\n", robot->name);
        robot->x += 10;
        robot->y += 10;
    } else if (strcmp(command->action, "turn") == 0) {
        printf("Robot %s is turning...\n", robot->name);
        robot->direction += 90;
    } else {
        printf("Invalid command: %s\n", command->action);
    }
}

// Function to run the program
void run_program() {
    int choice;
    while (1) {
        printf("What would you like to do?\n");
        printf("1. Add a robot\n");
        printf("2. Add a command\n");
        printf("3. Execute commands\n");
        printf("4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char name[50];
                int x, y, direction;
                printf("Enter the name of the robot: ");
                scanf("%s", name);
                printf("Enter the x-coordinate of the robot: ");
                scanf("%d", &x);
                printf("Enter the y-coordinate of the robot: ");
                scanf("%d", &y);
                printf("Enter the direction of the robot (0-360): ");
                scanf("%d", &direction);
                add_robot(name, x, y, direction);
                break;
            case 2:
                char action[50];
                int robot_index;
                printf("Enter the name of the robot: ");
                scanf("%s", action);
                printf("Enter the index of the robot (0-%d): ", num_robots - 1);
                scanf("%d", &robot_index);
                add_command(action, robot_index);
                break;
            case 3:
                for (int i = 0; i < num_commands; i++) {
                    execute_command(&commands[i]);
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}

int main() {
    run_program();
    return 0;
}