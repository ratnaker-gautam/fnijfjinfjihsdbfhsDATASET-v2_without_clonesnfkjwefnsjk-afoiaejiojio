//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DRONES 10
#define MAX_COMMANDS 100

typedef struct {
    char name[20];
    int x, y, z;
} Drone;

typedef struct {
    char command[50];
    int parameter1, parameter2;
} Command;

Drone drones[MAX_DRONES];
Command commands[MAX_COMMANDS];
int num_drones = 0, num_commands = 0;

void add_drone(char* name, int x, int y, int z) {
    if (num_drones >= MAX_DRONES) {
        printf("Error: Maximum number of drones reached.\n");
        return;
    }

    strcpy(drones[num_drones].name, name);
    drones[num_drones].x = x;
    drones[num_drones].y = y;
    drones[num_drones].z = z;

    num_drones++;
}

void add_command(char* cmd, int p1, int p2) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }

    strcpy(commands[num_commands].command, cmd);
    commands[num_commands].parameter1 = p1;
    commands[num_commands].parameter2 = p2;

    num_commands++;
}

void execute_command(int index) {
    char* name = NULL;
    int i;

    for (i = 0; i < num_drones; i++) {
        if (strcmp(drones[i].name, commands[index].command) == 0) {
            name = drones[i].name;
            break;
        }
    }

    if (name == NULL) {
        printf("Error: Drone not found.\n");
        return;
    }

    switch (commands[index].command[0]) {
        case'm':
            printf("Moving drone %s...\n", name);
            break;
        case 'c':
            printf("Capturing image with drone %s...\n", name);
            break;
        default:
            printf("Unknown command.\n");
            break;
    }
}

int main() {
    add_drone("Drone1", 0, 0, 0);
    add_drone("Drone2", 10, 0, 0);

    add_command("move", 5, 0);
    add_command("capture", 0, 0);

    execute_command(0);
    execute_command(1);

    return 0;
}