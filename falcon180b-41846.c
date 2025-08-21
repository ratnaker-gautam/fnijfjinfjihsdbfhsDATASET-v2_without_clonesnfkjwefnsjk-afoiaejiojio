//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

typedef struct process {
    int pid;
    int status;
    char command[MAX_COMMAND_LENGTH];
} Process;

void add_process(Process *processes, int num_processes, int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == 0) {
            processes[i].pid = pid;
            return;
        }
    }
}

void remove_process(Process *processes, int num_processes, int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].pid = 0;
            return;
        }
    }
}

void print_processes(Process *processes, int num_processes) {
    printf("PID\tStatus\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid!= 0) {
            printf("%d\t", processes[i].pid);
            if (WIFEXITED(processes[i].status)) {
                printf("Exited with status %d\n", WEXITSTATUS(processes[i].status));
            } else if (WIFSIGNALED(processes[i].status)) {
                printf("Killed by signal %d\n", WTERMSIG(processes[i].status));
            } else {
                printf("Unknown status\n");
            }
            printf("%s", processes[i].command);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to run or type 'list' to view processes: ");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "list") == 0) {
            print_processes(processes, num_processes);
        } else {
            pid_t pid = fork();

            if (pid == 0) {
                execlp(command, command, NULL);
                exit(1);
            } else if (pid < 0) {
                perror("fork");
            } else {
                add_process(processes, num_processes, pid);
            }
        }
    }

    return 0;
}