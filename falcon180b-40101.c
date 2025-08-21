//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024
#define DELIM " "

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        // Do nothing
    }
}

int main() {
    int i, status;
    pid_t pid;
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    signal(SIGCHLD, sigchld_handler);

    while (1) {
        printf("Enter command to start new process or type 'list' to view processes:\n");
        fflush(stdout);
        fgets(processes[num_processes].command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(processes[num_processes].command, "list") == 0) {
            // List all running processes
            for (i = 0; i < num_processes; i++) {
                printf("%d: %s\n", processes[i].pid, processes[i].command);
            }
        } else {
            // Start new process
            pid = fork();

            if (pid == 0) {
                // Child process
                execlp(processes[num_processes].command, processes[num_processes].command, NULL);
                perror("execlp");
                exit(1);
            } else if (pid < 0) {
                // Error forking
                perror("fork");
            } else {
                // Parent process
                processes[num_processes].pid = pid;
                num_processes++;
            }
        }
    }

    return 0;
}