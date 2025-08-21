//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <wait.h>

#define MAX_PROCESSES 100

typedef struct process {
    pid_t pid;
    char name[16];
    int status;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(pid_t pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].name, name, 15);
    processes[num_processes].status = 0;

    num_processes++;
}

void remove_process(pid_t pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memset(&processes[i], 0, sizeof(Process));
            num_processes--;
            return;
        }
    }
}

void update_process_status(pid_t pid, int status) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = status;
            return;
        }
    }
}

void print_processes() {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%-6d %-15s %s\n", processes[i].pid, processes[i].name,
               processes[i].status == 0? "Running" : "Stopped");
    }
}

int main() {
    signal(SIGCHLD, SIG_IGN);

    add_process(getpid(), "viewer");

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}