//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLUGINS 10
#define MAX_PLUGIN_NAME_LENGTH 100
#define MAX_PLUGIN_COMMAND_LENGTH 1000

typedef struct {
    char name[MAX_PLUGIN_NAME_LENGTH];
    char command[MAX_PLUGIN_COMMAND_LENGTH];
} plugin_t;

int num_plugins = 0;
plugin_t plugins[MAX_PLUGINS];

void add_plugin(char *name, char *command) {
    if (num_plugins >= MAX_PLUGINS) {
        printf("Error: Maximum number of plugins reached.\n");
        return;
    }

    strncpy(plugins[num_plugins].name, name, MAX_PLUGIN_NAME_LENGTH);
    strncpy(plugins[num_plugins].command, command, MAX_PLUGIN_COMMAND_LENGTH);

    num_plugins++;
}

int main() {
    char input[MAX_PLUGIN_COMMAND_LENGTH];
    char *token;

    printf("Welcome to the C Browser Plugin Example Program!\n");

    while (1) {
        printf("Enter a command: ");
        fgets(input, MAX_PLUGIN_COMMAND_LENGTH, stdin);

        token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add_plugin") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Invalid command.\n");
                continue;
            }

            add_plugin(token, "");
        } else if (strcmp(token, "list_plugins") == 0) {
            for (int i = 0; i < num_plugins; i++) {
                printf("%s\n", plugins[i].name);
            }
        } else {
            printf("Error: Invalid command.\n");
        }
    }

    return 0;
}