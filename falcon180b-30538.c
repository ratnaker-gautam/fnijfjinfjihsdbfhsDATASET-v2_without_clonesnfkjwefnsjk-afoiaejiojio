//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        printf("Enter the PID of a process to monitor or type 'q' to quit: ");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        if (strcmp(input, "q") == 0) {
            break;
        }

        pid_t pid = atoi(input);
        if (pid <= 0) {
            printf("Invalid PID.\n");
            continue;
        }

        char command[MAX_COMMAND_LENGTH];
        sprintf(command, "ps -p %d -o command=", pid);
        FILE *fp = popen(command, "r");
        if (fp == NULL) {
            printf("Error: %s\n", strerror(errno));
            continue;
        }

        if (fgets(command, MAX_COMMAND_LENGTH, fp) == NULL) {
            printf("Error: %s\n", strerror(errno));
            pclose(fp);
            continue;
        }

        processes[num_processes].pid = pid;
        strcpy(processes[num_processes].command, command);
        num_processes++;

        pclose(fp);
    }

    if (num_processes > 0) {
        print_processes(processes, num_processes);
    }

    return 0;
}