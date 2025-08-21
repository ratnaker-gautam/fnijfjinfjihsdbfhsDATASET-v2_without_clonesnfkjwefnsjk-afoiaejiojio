//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLUGINS 10

typedef struct {
    char *name;
    void (*init)(void);
    void (*destroy)(void);
    int (*handle_request)(char *request);
} Plugin;

int num_plugins = 0;
Plugin *plugins[MAX_PLUGINS];

void register_plugin(Plugin *plugin) {
    if (num_plugins >= MAX_PLUGINS) {
        printf("Error: Too many plugins registered\n");
        return;
    }

    plugins[num_plugins] = plugin;
    num_plugins++;
}

int handle_request(char *request) {
    int i;
    for (i = 0; i < num_plugins; i++) {
        if (plugins[i]->handle_request!= NULL &&
            plugins[i]->handle_request(request) == 1) {
            return 1;
        }
    }

    printf("Request not handled by any plugin\n");
    return 0;
}

int main() {
    Plugin plugin1 = {
       .name = "Plugin 1",
       .init = NULL,
       .destroy = NULL,
       .handle_request = NULL
    };

    Plugin plugin2 = {
       .name = "Plugin 2",
       .init = NULL,
       .destroy = NULL,
       .handle_request = NULL
    };

    register_plugin(&plugin1);
    register_plugin(&plugin2);

    char *request = "GET / HTTP/1.1";
    int handled = handle_request(request);

    if (handled) {
        printf("Request handled by a plugin\n");
    } else {
        printf("Request not handled by any plugin\n");
    }

    return 0;
}