//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20
#define PI 3.14159265358979323846

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    float parameters[3];
} Command;

int num_commands = 0;
Command commands[MAX_COMMANDS];

void add_command(char* cmd) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }
    strcpy(commands[num_commands].command, cmd);
    num_commands++;
}

void execute_command(int index) {
    if (index < 0 || index >= num_commands) {
        printf("Error: Invalid command index.\n");
        return;
    }
    Command* cmd = &commands[index];
    if (strcmp(cmd->command, "takeoff") == 0) {
        printf("Taking off...\n");
    } else if (strcmp(cmd->command, "land") == 0) {
        printf("Landing...\n");
    } else if (strcmp(cmd->command, "move") == 0) {
        float distance = cmd->parameters[0];
        float speed = cmd->parameters[1];
        float time = distance / speed;
        float height = cmd->parameters[2];
        float angle = atan(height / distance);
        printf("Moving %.2f meters in %.2f seconds at a speed of %.2f m/s and an angle of %.2f radians...\n", distance, time, speed, angle);
    } else {
        printf("Error: Unknown command.\n");
    }
}

int main() {
    add_command("takeoff");
    add_command("land");
    add_command("move 10.0 2.0 5.0");
    int choice;
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Add command\n");
        printf("2. Execute command\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            char cmd[MAX_COMMAND_LENGTH];
            printf("Enter command: ");
            scanf("%s", cmd);
            add_command(cmd);
            break;
        case 2:
            int index;
            printf("Enter command index: ");
            scanf("%d", &index);
            execute_command(index);
            break;
        case 3:
            exit(0);
        default:
            printf("Error: Invalid choice.\n");
        }
    }
    return 0;
}