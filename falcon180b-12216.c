//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    // Get list of running processes
    FILE *fp;
    char line[MAX_COMMAND_LENGTH];
    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(processes[num_processes].command, line + 6);
            processes[num_processes].pid = getpid();
            num_processes++;
        }
    }

    fclose(fp);

    // Get list of child processes
    int status;
    while (num_processes < MAX_PROCESSES) {
        int pid = waitpid(-1, &status, WNOHANG);
        if (pid == -1) {
            break;
        }

        int i;
        for (i = 0; i < num_processes; i++) {
            if (processes[i].pid == pid) {
                break;
            }
        }

        if (i == num_processes) {
            strcpy(processes[num_processes].command, "Unknown");
            processes[num_processes].pid = pid;
            num_processes++;
        }
    }

    // Print list of processes
    printf("Process ID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }

    return 0;
}