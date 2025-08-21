//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLUGINS 10
#define MAX_NAME_LEN 50
#define MAX_COMMAND_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char command[MAX_COMMAND_LEN];
} Plugin;

int num_plugins = 0;
Plugin plugins[MAX_PLUGINS];

void add_plugin(char *name, char *command) {
    if (num_plugins >= MAX_PLUGINS) {
        printf("Error: Too many plugins\n");
        return;
    }
    strcpy(plugins[num_plugins].name, name);
    strcpy(plugins[num_plugins].command, command);
    num_plugins++;
}

void run_plugin(char *name) {
    int i;
    for (i = 0; i < num_plugins; i++) {
        if (strcmp(plugins[i].name, name) == 0) {
            system(plugins[i].command);
            return;
        }
    }
    printf("Error: Plugin not found\n");
}

void list_plugins() {
    int i;
    for (i = 0; i < num_plugins; i++) {
        printf("%s\n", plugins[i].name);
    }
}

int main() {
    add_plugin("Google", "firefox https://www.google.com");
    add_plugin("YouTube", "firefox https://www.youtube.com");
    add_plugin("Wikipedia", "firefox https://www.wikipedia.org");

    while (1) {
        printf("1. Run plugin\n2. List plugins\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char name[MAX_NAME_LEN];
                printf("Enter plugin name: ");
                scanf("%s", name);
                run_plugin(name);
                break;
            }
            case 2: {
                list_plugins();
                break;
            }
            case 3: {
                exit(0);
            }
            default: {
                printf("Error: Invalid choice\n");
            }
        }
    }

    return 0;
}