//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DRONES 10
#define MAX_COMMANDS 5
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char name[20];
    int x;
    int y;
    int z;
    int speed;
} Drone;

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int (*function)(Drone*, char*);
} Command;

Drone drones[MAX_DRONES];
Command commands[MAX_COMMANDS];
int num_drones = 0;
int num_commands = 0;

void add_drone(char* name) {
    if (num_drones >= MAX_DRONES) {
        printf("Error: Maximum number of drones reached.\n");
        return;
    }
    strcpy(drones[num_drones].name, name);
    drones[num_drones].x = 0;
    drones[num_drones].y = 0;
    drones[num_drones].z = 0;
    drones[num_drones].speed = 0;
    num_drones++;
}

void add_command(char* command, int (*function)(Drone*, char*)) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }
    strcpy(commands[num_commands].command, command);
    commands[num_commands].function = function;
    num_commands++;
}

void execute_command(char* command) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(command, commands[i].command) == 0) {
            for (int j = 0; j < num_drones; j++) {
                commands[i].function(&drones[j], command);
            }
            break;
        }
    }
}

int move_drone(Drone* drone, char* direction) {
    if (strcmp(direction, "up") == 0) {
        drone->z++;
    } else if (strcmp(direction, "down") == 0) {
        drone->z--;
    } else if (strcmp(direction, "left") == 0) {
        drone->x--;
    } else if (strcmp(direction, "right") == 0) {
        drone->x++;
    }
    return 0;
}

int set_speed_drone(Drone* drone, char* speed) {
    drone->speed = atoi(speed);
    return 0;
}

int main() {
    add_drone("Drone 1");
    add_drone("Drone 2");
    add_command("move", move_drone);
    add_command("speed", set_speed_drone);
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        scanf("%s", input);
        execute_command(input);
    }
    return 0;
}