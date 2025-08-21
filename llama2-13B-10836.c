//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PROCESSES 10
#define MAX_CMD_LEN 100

struct process {
    int pid;
    char *command;
    char *args;
};

int main(void) {
    char *cmd_buffer = malloc(MAX_CMD_LEN);
    struct process processes[MAX_PROCESSES];
    int i, j;

    // Initialize the process array
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = -1;
        processes[i].command = NULL;
        processes[i].args = NULL;
    }

    // Read commands from the user
    while (1) {
        printf("$ ");
        fgets(cmd_buffer, MAX_CMD_LEN, stdin);
        cmd_buffer[strcspn(cmd_buffer, "\n")] = 0; // trim newline

        // Tokenize the command
        char *token = strtok(cmd_buffer, " ");
        int token_count = 0;
        while (token != NULL && token_count < MAX_CMD_LEN) {
            processes[i].command = token;
            token = strtok(NULL, " ");
            token_count++;
        }

        // Execute the command
        if (execv(processes[i].command, processes[i].args) == -1) {
            perror("execv");
            exit(1);
        }

        // Wait for the command to finish
        wait(NULL);
    }

    return 0;
}