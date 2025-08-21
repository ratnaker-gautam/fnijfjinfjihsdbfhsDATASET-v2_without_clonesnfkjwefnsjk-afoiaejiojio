//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: Donald Knuth
/*
 * Knuth-ful Smart Home Light Control Example
 *
 * This program emulates a smart home light control system, allowing the user to
 * control the lights in their home using a variety of commands. The program is
 * written in a Donald Knuth-inspired style, featuring extensive use of literate
 * programming techniques and a focus on simplicity and clarity.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*
 * Constants
 */

#define MAX_LIGHTS 100
#define MAX_COMMAND_LENGTH 100

/*
 * Types
 */

typedef enum {
    LIGHT_OFF,
    LIGHT_ON
} light_state;

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    light_state state;
} light;

/*
 * Global variables
 */

light lights[MAX_LIGHTS];
int num_lights = 0;

/*
 * Functions
 */

void add_light(char *name) {
    if (num_lights >= MAX_LIGHTS) {
        fprintf(stderr, "Error: cannot add more lights\n");
        exit(1);
    }

    strcpy(lights[num_lights].name, name);
    lights[num_lights].state = LIGHT_OFF;
    num_lights++;
}

void turn_light_on(char *name) {
    int i;

    for (i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_ON;
            return;
        }
    }

    fprintf(stderr, "Error: no such light: %s\n", name);
    exit(1);
}

void turn_light_off(char *name) {
    int i;

    for (i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_OFF;
            return;
        }
    }

    fprintf(stderr, "Error: no such light: %s\n", name);
    exit(1);
}

void print_lights() {
    int i;

    for (i = 0; i < num_lights; i++) {
        printf("%s: %s\n", lights[i].name,
            lights[i].state == LIGHT_ON ? "on" : "off");
    }
}

void parse_command(char *command) {
    char *name, *action;

    /*
     * Parse the command into a name and an action.
     */
    name = strtok(command, " ");
    action = strtok(NULL, " ");

    /*
     * Execute the command.
     */
    if (strcmp(action, "on") == 0) {
        turn_light_on(name);
    } else if (strcmp(action, "off") == 0) {
        turn_light_off(name);
    } else {
        fprintf(stderr, "Error: invalid command: %s\n", command);
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    char command[MAX_COMMAND_LENGTH];

    /*
     * Add some lights to the system.
     */
    add_light("kitchen");
    add_light("living room");
    add_light("bedroom");

    /*
     * Read commands from the user and execute them.
     */
    while (1) {
        printf("> ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        /*
         * Remove the newline character from the command.
         */
        command[strlen(command) - 1] = '\0';

        /*
         * Parse and execute the command.
         */
        parse_command(command);

        /*
         * Print the current state of the lights.
         */
        print_lights();
    }

    return 0;
}