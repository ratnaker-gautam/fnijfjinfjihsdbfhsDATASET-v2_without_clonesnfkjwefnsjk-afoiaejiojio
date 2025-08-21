//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ken Thompson
/*
 * Basic Unix-like Shell
 *
 * Author: Ken Thompson
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_CMD_LEN 128
#define MAX_ARGS 16

char* prompt = ">>> ";

void print_prompt() {
    printf("%s", prompt);
}

void execute_command(char* cmd) {
    char* args[MAX_ARGS];
    int argc = 0;
    char* token;

    token = strtok(cmd, " ");
    while (token != NULL) {
        args[argc++] = token;
        token = strtok(NULL, " ");
    }

    if (argc == 0) {
        return;
    }

    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }

    execvp(args[0], args);
}

int main() {
    char cmd[MAX_CMD_LEN];

    print_prompt();
    while (fgets(cmd, MAX_CMD_LEN, stdin) != NULL) {
        execute_command(cmd);
        print_prompt();
    }

    return 0;
}