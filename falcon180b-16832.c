//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_PROCESSES 100
#define MAX_LINE_LENGTH 1024

struct process {
    pid_t pid;
    char name[MAX_LINE_LENGTH];
    int status;
};

void print_processes(struct process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d - %s - %d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        int status;
        pid_t child_pid = wait(&status);

        if (child_pid == -1) {
            perror("wait");
            exit(1);
        }

        if (WIFEXITED(status)) {
            printf("Process %d exited with status %d\n", child_pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Process %d was killed by signal %d\n", child_pid, WTERMSIG(status));
        } else {
            printf("Unknown process status for PID %d\n", child_pid);
        }

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].pid == child_pid) {
                processes[i].status = status;
                break;
            }
        }

        if (num_processes < MAX_PROCESSES - 1) {
            num_processes++;
        }

        print_processes(processes, num_processes);
    }

    return 0;
}