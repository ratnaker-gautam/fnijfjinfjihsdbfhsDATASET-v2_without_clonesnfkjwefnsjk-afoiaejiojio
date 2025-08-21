//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLUGINS 10
#define MAX_NAME_LEN 50

// Plugin structure
typedef struct {
    char name[MAX_NAME_LEN];
    void (*func)(void);
} plugin_t;

// Plugin array
plugin_t plugins[MAX_PLUGINS];
int num_plugins = 0;

// Load plugin function
void load_plugin(char* name, void (*func)(void)) {
    int i;
    for (i = 0; i < num_plugins; i++) {
        if (strcmp(plugins[i].name, name) == 0) {
            printf("Plugin %s already loaded.\n", name);
            return;
        }
    }
    if (num_plugins >= MAX_PLUGINS) {
        printf("Maximum number of plugins reached.\n");
        return;
    }
    strcpy(plugins[num_plugins].name, name);
    plugins[num_plugins].func = func;
    num_plugins++;
    printf("Plugin %s loaded successfully.\n", name);
}

// Unload plugin function
void unload_plugin(char* name) {
    int i;
    for (i = 0; i < num_plugins; i++) {
        if (strcmp(plugins[i].name, name) == 0) {
            memset(&plugins[i], 0, sizeof(plugin_t));
            printf("Plugin %s unloaded successfully.\n", name);
            return;
        }
    }
    printf("Plugin %s not found.\n", name);
}

// Call all loaded plugins
void call_plugins(void) {
    int i;
    for (i = 0; i < num_plugins; i++) {
        if (plugins[i].func!= NULL) {
            plugins[i].func();
        }
    }
}

// Example plugin function
void example_plugin(void) {
    printf("Hello from the example plugin!\n");
}

int main(int argc, char* argv[]) {
    load_plugin("example", example_plugin);
    call_plugins();
    unload_plugin("example");
    return 0;
}