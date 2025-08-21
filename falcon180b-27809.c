//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_PROCESSES 100

struct process {
    int pid;
    int priority;
    int status;
    char *name;
};

void add_process(struct process *processes, int num_processes, char *name, int priority) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            processes[i].pid = fork();
            if (processes[i].pid == 0) {
                printf("Process %s started with PID %d\n", name, getpid());
                execlp(name, name, NULL);
            } else {
                wait(NULL);
            }
            processes[i].status = 1;
            processes[i].priority = priority;
            return;
        }
    }
}

void print_processes(struct process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].status == 1) {
            printf("Process %s with PID %d has priority %d\n", processes[i].name, processes[i].pid, processes[i].priority);
        }
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    add_process(processes, num_processes, "process1.exe", 5);
    add_process(processes, num_processes, "process2.exe", 3);
    add_process(processes, num_processes, "process3.exe", 7);

    print_processes(processes, num_processes);

    return 0;
}