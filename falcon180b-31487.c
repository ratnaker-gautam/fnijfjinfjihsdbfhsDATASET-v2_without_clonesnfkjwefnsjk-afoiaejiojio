//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20
#define MAX_ROOMS 10
#define MAX_ROOM_LENGTH 20

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int room;
    int state;
} Command;

void add_command(Command *commands, int num_commands, char *command, int room, int state) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }

    strcpy(commands[num_commands].command, command);
    commands[num_commands].room = room;
    commands[num_commands].state = state;

    num_commands++;
}

void execute_commands(Command *commands, int num_commands) {
    for (int i = 0; i < num_commands; i++) {
        if (commands[i].state == 1) {
            printf("Turning on lights in room %d.\n", commands[i].room);
        } else {
            printf("Turning off lights in room %d.\n", commands[i].room);
        }
    }
}

int main() {
    int num_commands = 0;
    Command commands[MAX_COMMANDS];

    add_command(commands, num_commands, "turn on living room lights", 1, 1);
    add_command(commands, num_commands, "turn off kitchen lights", 2, 0);
    add_command(commands, num_commands, "turn on bedroom lights", 3, 1);

    execute_commands(commands, num_commands);

    return 0;
}