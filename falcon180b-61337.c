//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 1024

typedef struct process {
    int pid;
    char name[64];
    int status;
} Process;

void read_processes(Process* processes) {
    char path[1024];
    snprintf(path, sizeof(path), "/proc/%d/cmdline", getpid());
    FILE* fp = fopen(path, "r");
    if (fp == NULL) {
        strcpy(processes[0].name, "No name");
    } else {
        fgets(processes[0].name, sizeof(processes[0].name), fp);
        fclose(fp);
    }
    for (int i = 1; i < MAX_PROCESSES; i++) {
        snprintf(path, sizeof(path), "/proc/%d/cmdline", i);
        fp = fopen(path, "r");
        if (fp == NULL) {
            strcpy(processes[i].name, "No name");
        } else {
            fgets(processes[i].name, sizeof(processes[i].name), fp);
            fclose(fp);
        }
        processes[i].pid = i;
        processes[i].status = -1;
    }
}

void update_processes(Process* processes) {
    for (int i = 1; i < MAX_PROCESSES; i++) {
        if (processes[i].status == -1) {
            processes[i].status = waitpid(i, NULL, WNOHANG);
        }
    }
}

void print_processes(Process* processes) {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].status!= -1) {
            printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    read_processes(processes);

    while (1) {
        print_processes(processes);
        update_processes(processes);
        sleep(1);
    }

    return 0;
}