//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char proc_file[30] = "/proc/";
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    strcat(proc_file, "self/task");
    int fd = open(proc_file, O_RDONLY);
    if (fd == -1) {
        printf("Error opening /proc/self/task\n");
        exit(1);
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, fd)!= NULL) {
        if (strncmp(line, "Pid:", 4) == 0) {
            int pid = atoi(&line[5]);
            if (num_processes >= MAX_PROCESSES) {
                printf("Error: Maximum number of processes exceeded\n");
                exit(1);
            }
            processes[num_processes].pid = pid;
            strcpy(processes[num_processes].command, "");
        } else if (strncmp(line, "Cmdline:", 8) == 0) {
            strcpy(&processes[num_processes].command[0], &line[9]);
        }
    }

    close(fd);
    num_processes++;

    print_processes(processes, num_processes);

    return 0;
}