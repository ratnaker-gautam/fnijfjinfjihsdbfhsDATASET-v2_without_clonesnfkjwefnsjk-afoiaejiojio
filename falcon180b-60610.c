//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t processes[], int num_processes) {
    printf("PID\tCOMMAND\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    FILE *fp;
    char line[MAX_COMMAND_LENGTH];

    fp = fopen("/proc/self/cmdline", "r");
    if (fp == NULL) {
        printf("Error: failed to open /proc/self/cmdline\n");
        return 1;
    }

    fgets(line, MAX_COMMAND_LENGTH, fp);
    strcpy(processes[num_processes].command, line);
    processes[num_processes].pid = getpid();
    num_processes++;

    fclose(fp);

    while (num_processes < MAX_PROCESSES) {
        char path[MAX_COMMAND_LENGTH];
        sprintf(path, "/proc/%d/cmdline", getpid());

        fp = fopen(path, "r");
        if (fp == NULL) {
            break;
        }

        fgets(line, MAX_COMMAND_LENGTH, fp);
        strcpy(processes[num_processes].command, line);
        processes[num_processes].pid = getpid();
        num_processes++;

        fclose(fp);
    }

    print_processes(processes, num_processes);

    return 0;
}