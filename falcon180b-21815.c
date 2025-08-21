//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define PROCESS_NAME_LENGTH 100

typedef struct {
    int pid;
    char name[PROCESS_NAME_LENGTH];
    int status;
} Process;

void read_processes(Process *processes) {
    char proc_file[20];
    char line[100];
    FILE *fp;
    int count = 0;

    for (int i = 1; i <= getpid(); i++) {
        sprintf(proc_file, "/proc/%d/cmdline", i);
        fp = fopen(proc_file, "r");

        if (fp == NULL) {
            continue;
        }

        fgets(line, 100, fp);
        fclose(fp);

        strncpy(processes[count].name, line, PROCESS_NAME_LENGTH);
        processes[count].pid = i;
        processes[count].status = 1;
        count++;

        if (count >= MAX_PROCESSES) {
            break;
        }
    }
}

void update_processes(Process *processes) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].status == 1) {
            int status;
            waitpid(processes[i].pid, &status, WNOHANG);

            if (WIFEXITED(status)) {
                processes[i].status = 0;
            }
        }
    }
}

void display_processes(Process *processes) {
    printf("PID\tName\tStatus\n");

    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].status == 1) {
            printf("%d\t%s\tRunning\n", processes[i].pid, processes[i].name);
        } else {
            printf("%d\t%s\tTerminated\n", processes[i].pid, processes[i].name);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];

    read_processes(processes);

    while (1) {
        display_processes(processes);
        update_processes(processes);
        sleep(1);
    }

    return 0;
}