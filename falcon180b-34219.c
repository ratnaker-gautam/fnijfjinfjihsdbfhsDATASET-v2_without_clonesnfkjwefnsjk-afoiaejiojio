//Falcon-180B DATASET v1.0 Category: System administration ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 50
#define MAX_ARGUMENTS 10
#define MAX_ARGUMENT_LENGTH 50

int num_commands = 0;
char commands[MAX_COMMANDS][MAX_COMMAND_LENGTH];
char arguments[MAX_COMMANDS][MAX_ARGUMENTS][MAX_ARGUMENT_LENGTH];

void add_command(char* cmd, char* args) {
    strcpy(commands[num_commands], cmd);
    strcpy(arguments[num_commands][0], args);
    num_commands++;
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    int i, j;

    printf("Welcome to the post-apocalyptic system administration tool.\n");
    printf("Enter commands in the following format: command argument1 argument2...\n");

    while(1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if(strlen(input) == 0) {
            printf("\n");
            continue;
        }

        char* token = strtok(input, " ");
        if(token == NULL) {
            printf("\n");
            continue;
        }

        add_command(token, "");

        for(i = 1; i < num_commands; i++) {
            if(strcmp(commands[i], token) == 0) {
                printf("Error: Command already exists.\n");
                break;
            }
        }

        if(i == num_commands) {
            printf("Command added successfully.\n");
        }
    }

    return 0;
}