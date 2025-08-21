//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CMD_LEN 256

typedef struct ShellState {
    char **cmd_history;
    int cmd_history_size;
    char current_cmd[MAX_CMD_LEN];
    int current_cmd_pos;
    int is_prompt_shown;
} ShellState;

ShellState shell_state;

void shell_init() {
    shell_state.cmd_history = NULL;
    shell_state.cmd_history_size = 0;
    shell_state.current_cmd[0] = '\0';
    shell_state.current_cmd_pos = 0;
    shell_state.is_prompt_shown = 0;
}

void shell_prompt() {
    if (!shell_state.is_prompt_shown) {
        write(1, "$ ", 2);
        shell_state.is_prompt_shown = 1;
    }
}

void shell_read_cmd() {
    shell_prompt();
    read(0, shell_state.current_cmd, MAX_CMD_LEN - 1);
    shell_state.current_cmd[MAX_CMD_LEN - 1] = '\0';
    shell_state.current_cmd_pos = 0;
}

void shell_process_cmd() {
    // Parse and execute the command
    printf("Command: %s\n", shell_state.current_cmd);
    system(shell_state.current_cmd);
    shell_state.cmd_history = realloc(shell_state.cmd_history, (shell_state.cmd_history_size + 1) * sizeof(char *));
    shell_state.cmd_history[shell_state.cmd_history_size++] = shell_state.current_cmd;
}

int main() {
    shell_init();

    while (1) {
        shell_read_cmd();
        shell_process_cmd();
    }

    return 0;
}