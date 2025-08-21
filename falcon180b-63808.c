//Falcon-180B DATASET v1.0 Category: System administration ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10

typedef struct {
    pid_t pid;
    int status;
} process_t;

int execute_command(const char* command, char* args[], int num_args) {
    pid_t pid;
    int status;
    int i;

    for (i = 0; i < num_args; i++) {
        args[i] = strdup(args[i]);
    }

    switch (pid = fork()) {
        case -1:
            perror("fork");
            return -1;
        case 0:
            if (execvp(command, args) == -1) {
                perror("execvp");
                exit(EXIT_FAILURE);
            }
            break;
        default:
            waitpid(pid, &status, 0);
            break;
    }

    for (i = 0; i < num_args; i++) {
        free(args[i]);
    }

    return status;
}

int main(int argc, char* argv[]) {
    char input_buffer[MAX_COMMAND_LENGTH];
    process_t process;

    printf("Enter commands to execute, type 'exit' to quit.\n");

    while (fgets(input_buffer, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        char* command = strtok(input_buffer, " ");
        char* args[MAX_ARGS];
        int num_args = 0;

        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "exit") == 0) {
            break;
        }

        while ((args[num_args] = strtok(NULL, " "))!= NULL) {
            num_args++;

            if (num_args >= MAX_ARGS) {
                printf("Too many arguments.\n");
                continue;
            }
        }

        process.pid = execute_command(command, args, num_args);

        if (process.pid == -1) {
            printf("Error executing command.\n");
        } else {
            printf("Command executed with pid %d.\n", process.pid);
        }
    }

    return 0;
}