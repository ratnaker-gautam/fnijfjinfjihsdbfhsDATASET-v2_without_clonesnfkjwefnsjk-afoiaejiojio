//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CMD_LEN 256

typedef struct ShellState {
    char **history;
    int history_size;
    char prompt[256];
    int is_interactive;
} ShellState;

ShellState shell_state = {
    .history = NULL,
    .history_size = 0,
    .prompt = "my-shell $ ",
    .is_interactive = 1
};

void shell_init() {
    shell_state.history = malloc(sizeof(char *) * shell_state.history_size);
    shell_state.history_size++;
    shell_state.history[0] = strdup("echo hello");
    shell_state.history[1] = strdup("ls -l");
}

int main() {
    shell_init();

    while (shell_state.is_interactive) {
        char cmd[MAX_CMD_LEN];
        char **args;

        printf("%s", shell_state.prompt);
        fgets(cmd, MAX_CMD_LEN, stdin);

        args = split_cmd(cmd);

        switch (execute_cmd(args)) {
            case 0:
                printf("Command executed successfully.\n");
                break;
            case 1:
                printf("Error executing command.\n");
                break;
            case 2:
                printf("Command not found.\n");
                break;
        }

        free(args);
    }

    return 0;
}

void split_cmd(char *cmd) {
    char **args = malloc(sizeof(char *) * 10);
    int i = 0;

    args[i++] = strtok(cmd, " ");
    while ((args[i] = strtok(NULL, " ")) != NULL) {
        i++;
    }

    return args;
}

int execute_cmd(char **args) {
    if (strcmp(args[0], "echo") == 0) {
        for (int i = 1; args[i] != NULL; i++) {
            printf("%s ", args[i]);
        }
        printf("\n");
        return 0;
    } else if (strcmp(args[0], "ls") == 0) {
        system("ls -l");
        return 0;
    } else {
        return 2;
    }
}