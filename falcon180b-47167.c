//Falcon-180B DATASET v1.0 Category: Firewall ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000
#define MAX_COMMANDS 100
#define MAX_ARGUMENTS 100

char *commands[MAX_COMMANDS] = {
    "ALLOW",
    "DENY",
    "LOG",
    "QUIT"
};

int num_commands = sizeof(commands) / sizeof(char *);

int add_rule(char *rule) {
    int i;
    char *token = strtok(rule, " ");
    if (strcmp(token, "ALLOW") == 0 || strcmp(token, "DENY") == 0) {
        for (i = 0; i < num_commands; i++) {
            if (strcmp(token, commands[i]) == 0) {
                return i;
            }
        }
    }
    return -1;
}

int evaluate_rule(int rule_index, char *packet) {
    if (strcmp(commands[rule_index], "ALLOW") == 0) {
        return 1;
    } else if (strcmp(commands[rule_index], "DENY") == 0) {
        return 0;
    } else if (strcmp(commands[rule_index], "LOG") == 0) {
        printf("Logged packet: %s\n", packet);
        return 1;
    }
    return -1;
}

int main() {
    char input[MAX_LENGTH];
    char *token;
    int i, j;

    printf("Welcome to the Medieval Firewall!\n");

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_LENGTH, stdin);

        token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        i = add_rule(token);
        if (i == -1) {
            printf("Invalid command.\n");
        } else {
            printf("Added rule: %s\n", token);
        }
    }

    return 0;
}