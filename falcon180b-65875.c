//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMMANDS 100
#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    int frequency;
    int last_accessed;
} Command;

void add_command(Command* commands, int num_commands, char* name) {
    int i;
    for (i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].name, name) == 0) {
            commands[i].frequency++;
            commands[i].last_accessed = time(NULL);
            return;
        }
    }
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: too many commands\n");
        exit(1);
    }
    strcpy(commands[num_commands].name, name);
    commands[num_commands].frequency = 1;
    commands[num_commands].last_accessed = time(NULL);
    num_commands++;
}

void sort_commands(Command* commands, int num_commands) {
    int i, j;
    for (i = 0; i < num_commands - 1; i++) {
        for (j = i + 1; j < num_commands; j++) {
            if (commands[j].frequency > commands[i].frequency) {
                Command temp = commands[i];
                commands[i] = commands[j];
                commands[j] = temp;
            }
        }
    }
}

void print_commands(Command* commands, int num_commands) {
    int i;
    printf("Commands:\n");
    for (i = 0; i < num_commands; i++) {
        printf("%s (%d)\n", commands[i].name, commands[i].frequency);
    }
}

int main() {
    int num_commands = 0;
    Command commands[MAX_COMMANDS];

    add_command(commands, num_commands, "ls");
    add_command(commands, num_commands, "cd");
    add_command(commands, num_commands, "mkdir");
    add_command(commands, num_commands, "rm");
    add_command(commands, num_commands, "touch");

    sort_commands(commands, num_commands);
    print_commands(commands, num_commands);

    return 0;
}