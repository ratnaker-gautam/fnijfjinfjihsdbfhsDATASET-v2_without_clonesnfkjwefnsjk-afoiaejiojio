//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLUGINS 10
#define MAX_PLUGIN_NAME_LENGTH 50
#define MAX_PLUGIN_COMMAND_LENGTH 100

typedef struct {
    char name[MAX_PLUGIN_NAME_LENGTH];
    char command[MAX_PLUGIN_COMMAND_LENGTH];
} Plugin;

int numPlugins = 0;
Plugin plugins[MAX_PLUGINS];

void addPlugin(char* name, char* command) {
    if (numPlugins >= MAX_PLUGINS) {
        printf("Error: Too many plugins\n");
        return;
    }
    strncpy(plugins[numPlugins].name, name, MAX_PLUGIN_NAME_LENGTH);
    strncpy(plugins[numPlugins].command, command, MAX_PLUGIN_COMMAND_LENGTH);
    numPlugins++;
}

void removePlugin(int index) {
    if (index >= 0 && index < numPlugins) {
        memset(&plugins[index], 0, sizeof(Plugin));
        numPlugins--;
    } else {
        printf("Error: Invalid plugin index\n");
    }
}

void listPlugins() {
    printf("Plugins:\n");
    for (int i = 0; i < numPlugins; i++) {
        printf("  %s (%s)\n", plugins[i].name, plugins[i].command);
    }
}

int main() {
    addPlugin("YouTube", "https://www.youtube.com/");
    addPlugin("Google", "https://www.google.com/");
    listPlugins();
    removePlugin(0);
    listPlugins();
    return 0;
}