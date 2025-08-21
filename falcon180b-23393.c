//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLUGINS 10
#define MAX_PLUGIN_NAME_LEN 50
#define MAX_PLUGIN_FILE_LEN 100

typedef struct {
    char name[MAX_PLUGIN_NAME_LEN];
    char file[MAX_PLUGIN_FILE_LEN];
} Plugin;

int numPlugins = 0;
Plugin plugins[MAX_PLUGINS];

void addPlugin(char* name, char* file) {
    if (numPlugins >= MAX_PLUGINS) {
        printf("Error: Maximum number of plugins reached.\n");
        return;
    }

    strcpy(plugins[numPlugins].name, name);
    strcpy(plugins[numPlugins].file, file);

    numPlugins++;
}

void removePlugin(int index) {
    if (index < 0 || index >= numPlugins) {
        printf("Error: Invalid plugin index.\n");
        return;
    }

    numPlugins--;

    for (int i = index; i < numPlugins; i++) {
        strcpy(plugins[i].name, plugins[i+1].name);
        strcpy(plugins[i].file, plugins[i+1].file);
    }
}

void listPlugins() {
    if (numPlugins == 0) {
        printf("No plugins installed.\n");
        return;
    }

    printf("Installed plugins:\n");
    for (int i = 0; i < numPlugins; i++) {
        printf("%d. %s (%s)\n", i+1, plugins[i].name, plugins[i].file);
    }
}

void runPlugin(int index) {
    if (index < 0 || index >= numPlugins) {
        printf("Error: Invalid plugin index.\n");
        return;
    }

    char cmd[100];
    sprintf(cmd, "\"%s\"", plugins[index].file);
    system(cmd);
}

int main() {
    addPlugin("Example Plugin 1", "example1.dll");
    addPlugin("Example Plugin 2", "example2.dll");

    listPlugins();

    runPlugin(1);

    removePlugin(1);

    listPlugins();

    return 0;
}