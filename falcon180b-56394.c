//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_PLUGINS 10
#define MAX_PLUGIN_NAME_LEN 64

typedef struct {
    char name[MAX_PLUGIN_NAME_LEN];
    void (*init)(void);
    void (*destroy)(void);
} Plugin;

static Plugin plugins[MAX_PLUGINS] = {0};
static int num_plugins = 0;

void plugin_init(void) {
    for (int i = 0; i < num_plugins; ++i) {
        plugins[i].init();
    }
}

void plugin_destroy(void) {
    for (int i = num_plugins - 1; i >= 0; --i) {
        plugins[i].destroy();
    }
}

int plugin_register(const char *name, void (*init_func)(void), void (*destroy_func)(void)) {
    if (num_plugins >= MAX_PLUGINS) {
        return -1;
    }

    strncpy(plugins[num_plugins].name, name, MAX_PLUGIN_NAME_LEN);
    plugins[num_plugins].init = init_func;
    plugins[num_plugins].destroy = destroy_func;

    ++num_plugins;

    return 0;
}

int main(int argc, char *argv[]) {
    plugin_register("Example Plugin", plugin_init, plugin_destroy);

    printf("Browser Plugin Example\n");
    printf("Registered %d plugins\n", num_plugins);

    return 0;
}