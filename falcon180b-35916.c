//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 50
#define MAX_COMMAND_LENGTH 80

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pid;
    int status;
} process_t;

void print_processes(process_t processes[], int num_processes) {
    printf("PID\tCOMMAND\tSTATUS\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_COMMAND_LENGTH / 2];
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0) {
            continue;
        }

        int pipefd[2];
        if (pipe(pipefd) == -1) {
            perror("pipe");
            exit(1);
        }

        pid_t childpid = fork();
        if (childpid == -1) {
            perror("fork");
            exit(1);
        } else if (childpid == 0) {
            // Child process
            close(pipefd[0]);
            dup2(pipefd[1], STDOUT_FILENO);
            close(pipefd[1]);

            args[0] = strtok(input, " ");
            for (int i = 1; i < MAX_COMMAND_LENGTH / 2; i++) {
                args[i] = strtok(NULL, " ");
            }
            args[MAX_COMMAND_LENGTH / 2 - 1] = NULL;

            execvp(args[0], args);
            perror("execvp");
            exit(1);
        } else {
            // Parent process
            close(pipefd[1]);
            processes[num_processes].pid = childpid;
            processes[num_processes].status = 0;
            strncpy(processes[num_processes].command, input, MAX_COMMAND_LENGTH);
            num_processes++;
        }
    }

    return 0;
}