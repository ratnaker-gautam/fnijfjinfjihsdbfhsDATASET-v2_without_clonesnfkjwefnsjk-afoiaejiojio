//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_PROCESS 64

// Global variables
char *commands[MAX_PROCESS];
int curr_process[MAX_PROCESS];
int next_process = 0;

void init_processes(void) {
    int i;

    for (i = 0; i < MAX_PROCESS; i++) {
        commands[i] = NULL;
        curr_process[i] = -1;
    }
}

void add_command(char *cmd) {
    int i;

    for (i = 0; i < MAX_PROCESS; i++) {
        if (commands[i] == NULL) {
            commands[i] = cmd;
            curr_process[i] = next_process;
            next_process++;
            break;
        }
    }
}

void execute_commands(void) {
    int i;

    for (i = 0; i < next_process; i++) {
        if (commands[i] != NULL) {
            int status;
            char *arglist[3];

            arglist[0] = commands[i];
            arglist[1] = NULL;
            arglist[2] = NULL;

            if (execv(commands[i], arglist) == -1) {
                perror("execv failed");
            }

            wait(&status);
        }
    }
}

int main(void) {
    init_processes();

    char *cmds[] = {"ls", "cat", "echo", "sleep 5"};
    int i;

    for (i = 0; i < sizeof(cmds) / sizeof(cmds[0]); i++) {
        add_command(cmds[i]);
    }

    execute_commands();

    return 0;
}