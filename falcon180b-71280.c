//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLUGINS 10
#define MAX_COMMANDS 10

typedef struct {
    char name[50];
    char command[100];
} plugin;

int num_plugins = 0;
plugin plugins[MAX_PLUGINS];

int add_plugin(char *name, char *command) {
    if (num_plugins >= MAX_PLUGINS) {
        printf("Error: Maximum number of plugins reached\n");
        return -1;
    }

    strcpy(plugins[num_plugins].name, name);
    strcpy(plugins[num_plugins].command, command);

    num_plugins++;

    return 0;
}

int run_plugin(char *name) {
    int i;

    for (i = 0; i < num_plugins; i++) {
        if (strcmp(plugins[i].name, name) == 0) {
            system(plugins[i].command);
            return 0;
        }
    }

    printf("Error: Plugin not found\n");
    return -1;
}

int main() {
    add_plugin("Google Chrome", "google-chrome");
    add_plugin("Firefox", "firefox");
    add_plugin("VLC", "vlc");

    char input[100];

    while (1) {
        printf("Enter plugin name: ");
        scanf("%s", input);

        int result = run_plugin(input);

        if (result == -1) {
            break;
        }
    }

    return 0;
}