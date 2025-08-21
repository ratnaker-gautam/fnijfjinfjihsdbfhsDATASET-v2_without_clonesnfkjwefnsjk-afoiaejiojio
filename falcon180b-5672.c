//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_COMMANDS 100
#define MAX_COMMAND_LENGTH 50
#define MAX_ARGUMENTS 10
#define MAX_ARGUMENT_LENGTH 50

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    char arguments[MAX_ARGUMENTS][MAX_ARGUMENT_LENGTH];
    int num_arguments;
} Command;

void add_command(Command* commands, int num_commands, char* command, char* arguments) {
    strcpy(commands[num_commands].command, command);
    strcpy(commands[num_commands].arguments[0], arguments);
    commands[num_commands].num_arguments = 1;
    num_commands++;
}

int main() {
    Command commands[MAX_COMMANDS];
    int num_commands = 0;
    char input[MAX_COMMAND_LENGTH];

    add_command(commands, num_commands, "ls", "-l");
    add_command(commands, num_commands, "cd", "");
    add_command(commands, num_commands, "mkdir", "");
    add_command(commands, num_commands, "rm", "");
    add_command(commands, num_commands, "touch", "");
    add_command(commands, num_commands, "date", "");

    while(1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char* command = strtok(input, " ");
        if(command == NULL) {
            continue;
        }

        int i;
        for(i = 0; i < num_commands; i++) {
            if(strcmp(command, commands[i].command) == 0) {
                int j;
                for(j = 0; j < commands[i].num_arguments; j++) {
                    if(commands[i].arguments[j][0] == '\0') {
                        printf("Argument %d required.\n", j + 1);
                        break;
                    }
                }
                if(j == commands[i].num_arguments) {
                    system(commands[i].command);
                    system(commands[i].arguments[0]);
                }
                break;
            }
        }

        if(i == num_commands) {
            system(input);
        }
    }

    return 0;
}