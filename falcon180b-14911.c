//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: careful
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
#define MAX_COMMAND_LENGTH 80

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        // Do nothing
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    while (1) {
        printf("\n");
        printf("Enter a command to run (or type 'q' to quit):\n");
        fflush(stdout);

        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        if (num_processes >= MAX_PROCESSES) {
            printf("Maximum number of processes reached.\n");
            continue;
        }

        pid_t pid = fork();

        if (pid == -1) {
            printf("Fork failed.\n");
            continue;
        } else if (pid == 0) {
            processes[num_processes].pid = getpid();
            strncpy(processes[num_processes].command, input, MAX_COMMAND_LENGTH);
            processes[num_processes].status = 0;

            execlp("/bin/sh", "sh", "-c", input, NULL);
            exit(1);
        } else {
            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].command, input, MAX_COMMAND_LENGTH);
            processes[num_processes].status = 0;

            num_processes++;
        }
    }

    for (int i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            kill(processes[i].pid, SIGTERM);
            waitpid(processes[i].pid, &processes[i].status, 0);
        }
    }

    return 0;
}