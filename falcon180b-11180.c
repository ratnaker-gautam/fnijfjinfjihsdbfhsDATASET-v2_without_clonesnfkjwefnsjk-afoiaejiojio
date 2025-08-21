//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        ;
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    while (1) {
        printf("\nEnter a command or type 'q' to quit: ");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        char *command = strtok(input, " ");
        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            continue;
        } else if (pid == 0) {
            if (execvp(command, &command) == -1) {
                perror("execvp");
                exit(1);
            }
        } else {
            processes[num_processes].pid = pid;
            strcpy(processes[num_processes].command, input);
            processes[num_processes].status = 0;
            num_processes++;
        }
    }

    for (int i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            kill(processes[i].pid, SIGKILL);
        }
    }

    return 0;
}