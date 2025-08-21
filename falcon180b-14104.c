//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 50

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

void add_process(Process *processes, int num_processes, int pid, char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH - 1);
    processes[num_processes].command[MAX_COMMAND_LENGTH - 1] = '\0';
    processes[num_processes].pid = pid;

    num_processes++;
}

void print_processes(Process *processes, int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

void monitor_processes(Process *processes, int num_processes) {
    while (1) {
        sleep(1);

        int status;
        pid_t pid = waitpid(-1, &status, WNOHANG);

        if (pid > 0) {
            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == pid) {
                    processes[i].pid = 0;
                    break;
                }
            }
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to execute (or type 'exit' to quit):\n");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "exit") == 0) {
            break;
        }

        pid_t pid = fork();

        if (pid == -1) {
            printf("Error: Fork failed.\n");
            continue;
        } else if (pid == 0) {
            execlp(command, command, NULL);
            perror("execlp");
            exit(1);
        } else {
            add_process(processes, num_processes, pid, command);
        }
    }

    print_processes(processes, num_processes);

    monitor_processes(processes, num_processes);

    return 0;
}