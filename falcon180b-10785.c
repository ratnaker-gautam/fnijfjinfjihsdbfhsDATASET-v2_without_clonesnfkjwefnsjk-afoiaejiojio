//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <stdint.h>
#include <limits.h>
#include <float.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>

#define MAX_NUM_PLUGINS 10

typedef struct plugin_t {
    char *name;
    void (*func)(char *);
} plugin_t;

plugin_t plugins[MAX_NUM_PLUGINS];
int num_plugins = 0;

void register_plugin(char *name, void (*func)(char *)) {
    if (num_plugins >= MAX_NUM_PLUGINS) {
        printf("Error: Maximum number of plugins reached.\n");
        return;
    }
    plugins[num_plugins].name = name;
    plugins[num_plugins].func = func;
    num_plugins++;
}

void call_plugin(char *plugin_name, char *input) {
    int i;
    for (i = 0; i < num_plugins; i++) {
        if (strcmp(plugins[i].name, plugin_name) == 0) {
            plugins[i].func(input);
            return;
        }
    }
    printf("Error: Plugin not found.\n");
}

void example_plugin(char *input) {
    printf("Input: %s\n", input);
}

int main() {
    register_plugin("example", example_plugin);
    call_plugin("example", "Hello, world!");
    return 0;
}