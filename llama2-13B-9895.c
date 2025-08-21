//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64

struct command {
    char *name;
    char *args[MAX_ARGS];
};

int main(void) {
    struct command *cmds = NULL;
    int num_cmds = 0;

    // Example 1: List all processes
    cmds = (struct command *)malloc(sizeof(struct command) * 2);
    cmds[0].name = "ps";
    cmds[0].args[0] = NULL;
    cmds[1].name = "grep";
    cmds[1].args[0] = "-e";
    cmds[1].args[1] = "httpd";

    run_commands(cmds, num_cmds);

    // Example 2: Kill all processes with name "httpd"
    cmds = (struct command *)malloc(sizeof(struct command) * 2);
    cmds[0].name = "kill";
    cmds[0].args[0] = "-9";
    cmds[1].name = "grep";
    cmds[1].args[0] = "-e";
    cmds[1].args[1] = "httpd";

    run_commands(cmds, num_cmds);

    // Example 3: Run a command and capture its output
    cmds = (struct command *)malloc(sizeof(struct command) * 2);
    cmds[0].name = "ls";
    cmds[0].args[0] = "-l";
    cmds[1].name = "grep";
    cmds[1].args[0] = "-e";
    cmds[1].args[1] = "file";

    run_commands(cmds, num_cmds);

    return 0;
}

void run_commands(struct command *cmds, int num_cmds) {
    int i;
    pid_t pid;
    int status;

    for (i = 0; i < num_cmds; i++) {
        pid = fork();
        if (pid == 0) {
            // Child process
            execv(cmds[i].name, cmds[i].args);
            perror("execv");
            exit(1);
        } else {
            wait(&status);
        }
    }
}