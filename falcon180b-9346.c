//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <errno.h>
#include <sys/wait.h>

#define BUF_SIZE 1024
#define MAX_COMMAND_SIZE 1024
#define MAX_ARGUMENTS 16

typedef struct {
    char **args;
    int num_args;
    pid_t pid;
} process_t;

void execute_command(char *command) {
    char *args[MAX_ARGUMENTS];
    char *token;
    int num_args = 0;
    process_t process;

    token = strtok(command, " ");
    while (token!= NULL) {
        args[num_args++] = token;
        token = strtok(NULL, " ");
    }
    args[num_args] = NULL;

    process.args = args;
    process.num_args = num_args;
    process.pid = fork();

    if (process.pid == -1) {
        printf("Error forking process\n");
        exit(1);
    } else if (process.pid == 0) {
        execvp(args[0], args);
        printf("Error executing command\n");
        exit(1);
    } else {
        waitpid(process.pid, NULL, 0);
    }
}

int main() {
    char input[MAX_COMMAND_SIZE];
    char *token;
    process_t process;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_SIZE, stdin);

        token = strtok(input, "\n");
        execute_command(token);
    }

    return 0;
}