//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 100

// Struct to hold command and its parameters
typedef struct {
    char command[MAX_COMMAND_LENGTH];
    char *parameter1;
    char *parameter2;
} command_t;

// Function prototypes
void execute_command(command_t *command);
bool is_valid_command(char *command);
void split_command_parameters(char *command, command_t *result);

int main() {
    char input[MAX_COMMAND_LENGTH];
    command_t command;

    printf("Enter commands:\n");

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if (is_valid_command(input)) {
            split_command_parameters(input, &command);
            execute_command(&command);
        } else {
            printf("Invalid command: %s\n", input);
        }
    }

    return 0;
}

bool is_valid_command(char *command) {
    if (strcmp(command, "takeoff") == 0 ||
        strcmp(command, "land") == 0 ||
        strcmp(command, "move_forward") == 0 ||
        strcmp(command, "move_backward") == 0 ||
        strcmp(command, "move_left") == 0 ||
        strcmp(command, "move_right") == 0) {
        return true;
    } else {
        return false;
    }
}

void split_command_parameters(char *command, command_t *result) {
    char *token = strtok(command, " ");
    strcpy(result->command, token);

    result->parameter1 = strtok(NULL, " ");
    result->parameter2 = strtok(NULL, " ");
}

void execute_command(command_t *command) {
    if (strcmp(command->command, "takeoff") == 0) {
        printf("Drone is taking off...\n");
    } else if (strcmp(command->command, "land") == 0) {
        printf("Drone is landing...\n");
    } else if (strcmp(command->command, "move_forward") == 0) {
        printf("Drone is moving forward...\n");
    } else if (strcmp(command->command, "move_backward") == 0) {
        printf("Drone is moving backward...\n");
    } else if (strcmp(command->command, "move_left") == 0) {
        printf("Drone is moving left...\n");
    } else if (strcmp(command->command, "move_right") == 0) {
        printf("Drone is moving right...\n");
    }
}