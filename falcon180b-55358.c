//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[64];
    int status;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes!\n");
        return;
    }

    Process *new_process = &processes[num_processes];
    new_process->pid = pid;
    new_process->status = 0;
    strcpy(new_process->name, "");

    num_processes++;
}

void update_process_name(int pid, char *name) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            strcpy(processes[i].name, name);
            break;
        }
    }
}

void print_processes() {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int main() {
    signal(SIGCHLD, SIG_IGN);

    add_process(getpid());
    add_process(1);

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}