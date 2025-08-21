//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CMD_LEN 256

typedef struct ShellState {
    char **history;
    int history_size;
    char prompt[256];
    char cmd[MAX_CMD_LEN];
    int cmd_pos;
    int exit_flag;
} ShellState;

ShellState shell_state;

void shell_init() {
    shell_state.history = NULL;
    shell_state.history_size = 0;
    shell_state.prompt[0] = '$';
    shell_state.cmd[0] = '\0';
    shell_state.cmd_pos = 0;
    shell_state.exit_flag = 0;
}

void shell_prompt() {
    printf("%s", shell_state.prompt);
    fflush(stdout);
}

void shell_read_cmd() {
    char *cmd_ptr = shell_state.cmd + shell_state.cmd_pos;
    int len = read(0, cmd_ptr, MAX_CMD_LEN - shell_state.cmd_pos);
    if (len > 0) {
        shell_state.cmd_pos += len;
    } else if (len == 0) {
        shell_state.exit_flag = 1;
    }
}

void shell_execute() {
    char **argv = NULL;
    char *ptr = shell_state.cmd;
    int i = 0;
    shell_state.history = realloc(shell_state.history, (shell_state.history_size + 1) * sizeof(char *));
    shell_state.history[shell_state.history_size++] = strdup(shell_state.cmd);

    // Strip the prompt and split the command into arguments
    while (*ptr) {
        if (*ptr == '$' || *ptr == '\0') {
            break;
        }
        argv = realloc(argv, (i + 1) * sizeof(char *));
        argv[i++] = ptr;
        ptr++;
    }

    // Execute the command
    execvp(argv[0], argv);
    perror("Error executing command");
    exit(1);
}

int main() {
    shell_init();

    while (!shell_state.exit_flag) {
        shell_prompt();
        shell_read_cmd();
        shell_execute();
    }

    return 0;
}