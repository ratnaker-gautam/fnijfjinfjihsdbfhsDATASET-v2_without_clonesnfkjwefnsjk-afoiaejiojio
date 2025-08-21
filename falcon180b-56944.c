//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLUGINS 10
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 200

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} plugin_t;

int num_plugins = 0;
plugin_t plugins[MAX_PLUGINS];

void add_plugin(char* name, char* value) {
    if(num_plugins >= MAX_PLUGINS) {
        printf("Error: too many plugins\n");
        return;
    }
    strcpy(plugins[num_plugins].name, name);
    strcpy(plugins[num_plugins].value, value);
    num_plugins++;
}

void remove_plugin(int index) {
    if(index < 0 || index >= num_plugins) {
        printf("Error: invalid index\n");
        return;
    }
    num_plugins--;
    for(int i=index; i<num_plugins; i++) {
        plugins[i] = plugins[i+1];
    }
}

void print_plugins() {
    printf("Plugins:\n");
    for(int i=0; i<num_plugins; i++) {
        printf("%s: %s\n", plugins[i].name, plugins[i].value);
    }
}

int main() {
    add_plugin("plugin1", "value1");
    add_plugin("plugin2", "value2");
    print_plugins();
    remove_plugin(1);
    print_plugins();
    return 0;
}