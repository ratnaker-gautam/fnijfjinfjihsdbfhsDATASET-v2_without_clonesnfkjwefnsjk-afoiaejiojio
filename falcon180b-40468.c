//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_PLUGINS 10
#define MAX_PLUGIN_NAME_LEN 64
#define MAX_PLUGIN_FILE_LEN 256

typedef struct {
    char name[MAX_PLUGIN_NAME_LEN + 1];
    char file[MAX_PLUGIN_FILE_LEN + 1];
} Plugin;

int num_plugins = 0;
Plugin plugins[MAX_PLUGINS];

void load_plugin(char *name, char *file) {
    if (num_plugins >= MAX_PLUGINS) {
        printf("Error: too many plugins loaded.\n");
        return;
    }
    strncpy(plugins[num_plugins].name, name, MAX_PLUGIN_NAME_LEN);
    strncpy(plugins[num_plugins].file, file, MAX_PLUGIN_FILE_LEN);
    num_plugins++;
}

void unload_plugin(int index) {
    if (index < 0 || index >= num_plugins) {
        printf("Error: invalid plugin index.\n");
        return;
    }
    num_plugins--;
    for (int i = index; i < num_plugins; i++) {
        plugins[i] = plugins[i + 1];
    }
}

void list_plugins() {
    printf("Loaded plugins:\n");
    for (int i = 0; i < num_plugins; i++) {
        printf("%s: %s\n", plugins[i].name, plugins[i].file);
    }
}

void run_plugin(char *name) {
    for (int i = 0; i < num_plugins; i++) {
        if (strcmp(plugins[i].name, name) == 0) {
            system(plugins[i].file);
            return;
        }
    }
    printf("Error: plugin not found.\n");
}

int main() {
    load_plugin("Example Plugin", "example_plugin.sh");
    list_plugins();
    run_plugin("Example Plugin");
    unload_plugin(0);
    list_plugins();
    return 0;
}