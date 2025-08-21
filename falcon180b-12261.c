//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_COMMANDS 100

#define LIGHT_ON 1
#define LIGHT_OFF 0

typedef struct {
    char name[20];
    int state;
} Light;

typedef struct {
    char command[20];
    int light_index;
} Command;

Light lights[MAX_LIGHTS];
Command commands[MAX_COMMANDS];
int num_lights = 0;
int num_commands = 0;

void add_light(char* name) {
    strcpy(lights[num_lights].name, name);
    lights[num_lights].state = LIGHT_OFF;
    num_lights++;
}

void add_command(char* command) {
    strcpy(commands[num_commands].command, command);
    commands[num_commands].light_index = -1;
    num_commands++;
}

void execute_command(int index) {
    char* command = commands[index].command;
    int light_index = commands[index].light_index;

    if (light_index == -1) {
        for (int i = 0; i < num_lights; i++) {
            if (strcmp(lights[i].name, command) == 0) {
                light_index = i;
                break;
            }
        }
    }

    if (light_index >= 0) {
        if (strcmp(command, "on") == 0) {
            lights[light_index].state = LIGHT_ON;
        } else if (strcmp(command, "off") == 0) {
            lights[light_index].state = LIGHT_OFF;
        } else {
            printf("Invalid command: %s\n", command);
        }
    } else {
        printf("Light not found: %s\n", command);
    }
}

int main() {
    add_light("Living room");
    add_light("Bedroom");
    add_light("Kitchen");

    add_command("on living room");
    add_command("off bedroom");
    add_command("on kitchen");
    add_command("off living room");

    for (int i = 0; i < num_commands; i++) {
        execute_command(i);
    }

    for (int i = 0; i < num_lights; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state == LIGHT_ON? "on" : "off");
    }

    return 0;
}