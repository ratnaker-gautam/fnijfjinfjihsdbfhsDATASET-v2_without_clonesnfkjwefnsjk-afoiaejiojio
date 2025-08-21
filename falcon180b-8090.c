//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 80
#define MAX_NUM_COMMANDS 100

typedef struct {
    char *command;
    int priority;
} Command;

int compare_commands(const void *a, const void *b) {
    Command *command_a = (Command *)a;
    Command *command_b = (Command *)b;

    if (command_a->priority > command_b->priority) {
        return -1;
    } else if (command_a->priority < command_b->priority) {
        return 1;
    } else {
        return 0;
    }
}

int read_commands(Command *commands, int num_commands) {
    char input_buffer[MAX_LINE_LENGTH];
    FILE *input_file = fopen("boot_commands.txt", "r");

    if (input_file == NULL) {
        printf("Error: Could not open boot_commands.txt file.\n");
        exit(1);
    }

    int num_commands_read = 0;

    while (fgets(input_buffer, MAX_LINE_LENGTH, input_file)!= NULL) {
        int command_length = strlen(input_buffer);

        if (command_length > 0 && input_buffer[command_length - 1] == '\n') {
            input_buffer[command_length - 1] = '\0';
        }

        if (num_commands_read >= num_commands) {
            printf("Warning: Maximum number of commands exceeded.\n");
            break;
        }

        commands[num_commands_read].command = strdup(input_buffer);
        commands[num_commands_read].priority = atoi(input_buffer);

        num_commands_read++;
    }

    fclose(input_file);

    qsort(commands, num_commands, sizeof(Command), compare_commands);

    return num_commands_read;
}

void execute_commands(Command *commands, int num_commands) {
    for (int i = 0; i < num_commands; i++) {
        printf("Executing command '%s' with priority %d...\n", commands[i].command, commands[i].priority);
        system(commands[i].command);
    }
}

int main() {
    Command commands[MAX_NUM_COMMANDS];
    int num_commands_read = read_commands(commands, MAX_NUM_COMMANDS);
    execute_commands(commands, num_commands_read);

    return 0;
}