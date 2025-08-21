//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process_info {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} ProcessInfo;

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        printf("Child process terminated.\n");
    }
}

int main(int argc, char *argv[]) {
    int num_processes = 0;
    ProcessInfo processes[MAX_PROCESSES];

    signal(SIGCHLD, sigchld_handler);

    while (1) {
        printf("Enter command to execute or type 'q' to quit: ");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "q") == 0) {
            break;
        }

        pid_t pid = fork();

        if (pid == -1) {
            printf("Fork failed.\n");
            continue;
        } else if (pid > 0) {
            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
            num_processes++;
        } else {
            execlp("/bin/sh", "sh", "-c", command, NULL);
            exit(1);
        }
    }

    for (int i = 0; i < num_processes; i++) {
        waitpid(processes[i].pid, &processes[i].status, 0);
        printf("Process %d terminated with status %d.\n", processes[i].pid, processes[i].status);
    }

    return 0;
}