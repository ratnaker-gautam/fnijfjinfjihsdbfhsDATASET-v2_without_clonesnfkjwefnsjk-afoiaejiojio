//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COMMAND_SIZE 100
#define MAX_COMMANDS 10
#define MAX_COMMAND_ARGUMENTS 10
#define MAX_ARGUMENT_SIZE 50

typedef struct {
    char command[MAX_COMMAND_SIZE];
    int arguments_count;
    char arguments[MAX_COMMAND_ARGUMENTS][MAX_ARGUMENT_SIZE];
} command_t;

void parse_command(command_t* command, char* input);

int main() {
    command_t commands[MAX_COMMANDS];
    int commands_count = 0;

    while(true) {
        printf("Enter command: ");
        char input[MAX_COMMAND_SIZE];
        fgets(input, MAX_COMMAND_SIZE, stdin);

        if(strcmp(input, "exit") == 0) {
            break;
        }

        parse_command(&commands[commands_count], input);
        commands_count++;
    }

    for(int i = 0; i < commands_count; i++) {
        printf("Command %d: %s ", i+1, commands[i].command);
        for(int j = 0; j < commands[i].arguments_count; j++) {
            printf(" %s", commands[i].arguments[j]);
        }
        printf("\n");
    }

    return 0;
}

void parse_command(command_t* command, char* input) {
    strcpy(command->command, "");
    command->arguments_count = 0;

    char* token = strtok(input, " ");
    while(token!= NULL) {
        if(command->arguments_count >= MAX_COMMAND_ARGUMENTS) {
            printf("Error: Too many arguments\n");
            return;
        }

        strcpy(command->arguments[command->arguments_count], token);
        command->arguments_count++;

        token = strtok(NULL, " ");
    }

    if(command->arguments_count == 0) {
        strcpy(command->command, input);
    }
}