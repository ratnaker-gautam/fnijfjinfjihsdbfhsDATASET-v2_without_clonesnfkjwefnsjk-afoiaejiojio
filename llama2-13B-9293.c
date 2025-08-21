//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PROCESS_COUNT 10
#define MAX_ARGS 256

struct process {
    pid_t pid;
    char *name;
    char *command[MAX_ARGS];
};

int main(void) {
    char *args[MAX_ARGS];
    char line[1024];
    struct process processes[MAX_PROCESS_COUNT];
    int i, j, status;

    // Initialize processes array
    for (i = 0; i < MAX_PROCESS_COUNT; i++) {
        processes[i].pid = 0;
        processes[i].name = NULL;
        for (j = 0; j < MAX_ARGS; j++) {
            processes[i].command[j] = NULL;
        }
    }

    // Read commands from standard input
    while (fgets(line, 1024, stdin) != NULL) {
        // Parse command
        char *token;
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }
        if (strcmp(token, "quit") == 0) {
            break;
        }
        // Add command to process array
        for (i = 0; i < MAX_PROCESS_COUNT; i++) {
            if (processes[i].pid == 0) {
                break;
            }
        }
        if (i == MAX_PROCESS_COUNT) {
            printf("Too many processes running. Quitting...\n");
            break;
        }
        processes[i].name = token;
        for (j = 0; j < MAX_ARGS; j++) {
            processes[i].command[j] = strtok(NULL, " ");
            if (processes[i].command[j] == NULL) {
                break;
            }
        }
        processes[i].pid = fork();
        if (processes[i].pid == 0) {
            // Child process
            execvp(processes[i].command[0], processes[i].command);
            perror("execvp");
            exit(1);
        } else {
            // Parent process
            wait(&status);
            printf("Process %s exited with status %d\n", processes[i].name, status);
        }
    }

    return 0;
}