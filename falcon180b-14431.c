//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 1000
#define MAX_COMMAND_LENGTH 100

typedef struct command_t {
    char name[MAX_COMMAND_LENGTH];
    char path[MAX_COMMAND_LENGTH];
} command_t;

int main() {
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    FILE *fp = fopen("commands.txt", "r");
    if (fp == NULL) {
        printf("Error: commands.txt not found.\n");
        return 1;
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        if (num_commands >= MAX_COMMANDS) {
            printf("Error: too many commands in commands.txt.\n");
            fclose(fp);
            return 1;
        }

        int len = strlen(line);
        if (len >= MAX_COMMAND_LENGTH) {
            printf("Error: command too long in commands.txt.\n");
            fclose(fp);
            return 1;
        }

        strcpy(commands[num_commands].name, line);
        fgets(line, MAX_COMMAND_LENGTH, fp);
        strcpy(commands[num_commands].path, line);

        num_commands++;
    }

    fclose(fp);

    if (num_commands == 0) {
        printf("Error: no commands found in commands.txt.\n");
        return 1;
    }

    int min_len = MAX_COMMAND_LENGTH;
    for (int i = 0; i < num_commands; i++) {
        int len = strlen(commands[i].name);
        if (len < min_len) {
            min_len = len;
        }
    }

    printf("Commands:\n");
    for (int i = 0; i < num_commands; i++) {
        printf("%-*s %s\n", min_len, commands[i].name, commands[i].path);
    }

    return 0;
}