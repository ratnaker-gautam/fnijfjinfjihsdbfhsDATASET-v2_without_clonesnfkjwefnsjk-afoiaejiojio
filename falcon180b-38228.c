//Falcon-180B DATASET v1.0 Category: System administration ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE_LEN 1024
#define MAX_COMMAND_LEN 64
#define MAX_COMMANDS 10

typedef struct {
    char *command;
    char *description;
} command_t;

command_t commands[MAX_COMMANDS] = {
    {"help", "Show a list of available commands"},
    {"time", "Show the current time"},
    {"date", "Show the current date"},
    {"uptime", "Show the system uptime"},
    {"users", "Show a list of logged-in users"},
    {"processes", "Show a list of running processes"},
    {"memory", "Show memory usage"},
    {"disk", "Show disk usage"},
    {"network", "Show network statistics"},
    {"exit", "Exit the program"}
};

int num_commands = sizeof(commands) / sizeof(commands[0]);

void print_commands() {
    printf("Available commands:\n");
    for (int i = 0; i < num_commands; i++) {
        printf("%s - %s\n", commands[i].command, commands[i].description);
    }
}

bool is_command(char *input) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(input, commands[i].command) == 0) {
            return true;
        }
    }
    return false;
}

int main() {
    char input[MAX_LINE_LEN];
    printf("Welcome to the C System Administration Example Program!\n");
    while (true) {
        printf("> ");
        fgets(input, MAX_LINE_LEN, stdin);
        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }
        if (is_command(token)) {
            char *command = strdup(token);
            char *description = strdup(commands[get_command_index(command)].description);
            system(description);
            free(command);
            free(description);
        } else {
            printf("Invalid command\n");
        }
    }
    return 0;
}

int get_command_index(char *command) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].command, command) == 0) {
            return i;
        }
    }
    return -1;
}