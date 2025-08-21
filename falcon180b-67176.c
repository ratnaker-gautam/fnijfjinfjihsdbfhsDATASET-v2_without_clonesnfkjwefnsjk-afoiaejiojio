//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/time.h>

#define MAX_PROCESSES 1000
#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESS_NAME_LENGTH 64

struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    char process_name[MAX_PROCESS_NAME_LENGTH];
    int status;
};

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        // Do nothing
    }
}

void print_processes(struct process *processes, int num_processes) {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    signal(SIGCHLD, sigchld_handler);

    while (1) {
        printf("Enter command to execute or type 'list' to view processes: ");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "list") == 0) {
            print_processes(processes, num_processes);
        } else {
            pid_t pid = fork();

            if (pid == -1) {
                printf("Fork failed\n");
            } else if (pid == 0) {
                strcpy(processes[num_processes].command, command);
                processes[num_processes].pid = getpid();
                processes[num_processes].status = 0;
                num_processes++;

                execlp("/bin/sh", "sh", "-c", command, NULL);
                printf("Command not found\n");
                exit(1);
            } else {
                processes[num_processes].pid = pid;
                strcpy(processes[num_processes].command, command);
                processes[num_processes].status = 0;
                num_processes++;
            }
        }
    }

    return 0;
}