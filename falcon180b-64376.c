//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 1024
#define STATUS_RUNNING 'R'
#define STATUS_SLEEPING 'S'
#define STATUS_ZOMBIE 'Z'
#define STATUS_STOPPED 'T'

struct process {
    pid_t pid;
    char name[MAX_COMMAND_LENGTH];
    char status;
};

void print_processes(struct process *processes, int num_processes) {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%c\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    FILE *fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        return 1;
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(processes[num_processes].name, line + 6);
        } else if (strncmp(line, "State:", 6) == 0) {
            processes[num_processes].status = line[7];
            num_processes++;
        }
    }

    fclose(fp);

    int max_processes = num_processes;

    while (1) {
        printf("Enter command (list, kill PID): ");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strncmp(command, "list", 4) == 0) {
            print_processes(processes, num_processes);
        } else if (strncmp(command, "kill ", 5) == 0) {
            int pid = atoi(command + 5);
            kill(pid, SIGKILL);
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}