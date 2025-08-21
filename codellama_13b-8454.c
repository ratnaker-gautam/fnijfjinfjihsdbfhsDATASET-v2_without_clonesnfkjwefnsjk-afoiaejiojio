//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_COMMANDS 100
#define MAX_ARGUMENTS 10

int main() {
    char commands[MAX_COMMANDS][MAX_ARGUMENTS];
    char* argv[MAX_ARGUMENTS];
    int command_count = 0;
    char line[100];

    while (1) {
        printf("$ ");
        fgets(line, sizeof(line), stdin);
        line[strcspn(line, "\n")] = 0;

        if (line[0] == 'q' && line[1] == 0) {
            break;
        }

        char* token = strtok(line, " ");
        int argc = 0;
        while (token != NULL) {
            argv[argc] = token;
            argc++;
            token = strtok(NULL, " ");
        }

        if (argc == 0) {
            continue;
        }

        if (argc > MAX_ARGUMENTS) {
            printf("Error: too many arguments\n");
            continue;
        }

        commands[command_count][0] = argv[0];
        for (int i = 1; i < argc; i++) {
            commands[command_count][i] = argv[i];
        }

        command_count++;
    }

    for (int i = 0; i < command_count; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            execvp(commands[i][0], commands[i]);
            printf("Error: command not found\n");
            exit(1);
        } else {
            wait(NULL);
        }
    }

    return 0;
}