//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLUGINS 10
#define MAX_PLUGIN_NAME_LENGTH 50

typedef struct {
    char name[MAX_PLUGIN_NAME_LENGTH];
    void (*init)(void);
    void (*destroy)(void);
} Plugin;

Plugin plugins[MAX_PLUGINS];
int num_plugins = 0;

void register_plugin(char* name, void (*init_fn)(void), void (*destroy_fn)(void)) {
    if (num_plugins >= MAX_PLUGINS) {
        printf("Error: Maximum number of plugins reached.\n");
        return;
    }

    strcpy(plugins[num_plugins].name, name);
    plugins[num_plugins].init = init_fn;
    plugins[num_plugins].destroy = destroy_fn;

    num_plugins++;
}

void init_plugins(void) {
    for (int i = 0; i < num_plugins; i++) {
        printf("Initializing plugin '%s'...\n", plugins[i].name);
        plugins[i].init();
    }
}

void destroy_plugins(void) {
    for (int i = num_plugins - 1; i >= 0; i--) {
        printf("Destroying plugin '%s'...\n", plugins[i].name);
        plugins[i].destroy();
    }
}

void example_plugin_init(void) {
    printf("Example plugin initialized.\n");
}

void example_plugin_destroy(void) {
    printf("Example plugin destroyed.\n");
}

int main(void) {
    register_plugin("Example Plugin", example_plugin_init, example_plugin_destroy);
    init_plugins();
    destroy_plugins();

    return 0;
}