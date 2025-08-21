//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_processes(process_t processes[], int num_processes) {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    while (num_processes < MAX_PROCESSES) {
        printf("Enter a process ID or type 'q' to quit: ");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        pid_t pid = atoi(input);

        if (pid <= 0) {
            printf("Invalid process ID.\n");
            continue;
        }

        if (num_processes >= MAX_PROCESSES) {
            printf("Maximum number of processes reached.\n");
            continue;
        }

        processes[num_processes].pid = pid;
        strcpy(processes[num_processes].command, input);
        processes[num_processes].status = 0;
        num_processes++;
    }

    printf("Enter the refresh interval in seconds: ");
    int refresh_interval;
    scanf("%d", &refresh_interval);

    while (1) {
        for (int i = 0; i < num_processes; i++) {
            int status;
            waitpid(processes[i].pid, &status, WNOHANG);

            if (status == 0) {
                continue;
            }

            processes[i].status = status;
        }

        print_processes(processes, num_processes);

        sleep(refresh_interval);
    }

    return 0;
}