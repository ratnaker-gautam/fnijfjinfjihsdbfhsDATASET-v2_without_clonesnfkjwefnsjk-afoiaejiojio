//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/syscall.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d - %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        printf("Enter process ID or 'q' to quit: ");
        char input[1024];
        fgets(input, 1024, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        int pid = atoi(input);

        if (pid <= 0) {
            printf("Invalid process ID\n");
            continue;
        }

        char command_buffer[MAX_COMMAND_LENGTH];
        sprintf(command_buffer, "/proc/%d/cmdline", pid);

        FILE *fp = fopen(command_buffer, "r");
        if (fp == NULL) {
            printf("Error opening process command line\n");
            continue;
        }

        fgets(processes[num_processes].command, MAX_COMMAND_LENGTH, fp);
        fclose(fp);

        processes[num_processes].pid = pid;
        num_processes++;
    }

    print_processes(processes, num_processes);

    return 0;
}