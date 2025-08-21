//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLUGINS 10
#define MAX_NAME_LEN 100
#define MAX_DESC_LEN 500

struct plugin {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    void (*init)();
    void (*destroy)();
};

int num_plugins = 0;
struct plugin plugins[MAX_PLUGINS];

void register_plugin(char* name, char* description, void (*init)(), void (*destroy)()) {
    if (num_plugins >= MAX_PLUGINS) {
        printf("Error: maximum number of plugins reached\n");
        exit(1);
    }
    strncpy(plugins[num_plugins].name, name, MAX_NAME_LEN);
    strncpy(plugins[num_plugins].description, description, MAX_DESC_LEN);
    plugins[num_plugins].init = init;
    plugins[num_plugins].destroy = destroy;
    num_plugins++;
}

void init_plugins() {
    for (int i = 0; i < num_plugins; i++) {
        plugins[i].init();
    }
}

void destroy_plugins() {
    for (int i = num_plugins - 1; i >= 0; i--) {
        plugins[i].destroy();
    }
}

int main() {
    register_plugin("Example Plugin", "This is an example plugin that does nothing.", NULL, NULL);
    init_plugins();
    printf("Plugins initialized\n");
    sleep(2);
    destroy_plugins();
    printf("Plugins destroyed\n");
    return 0;
}