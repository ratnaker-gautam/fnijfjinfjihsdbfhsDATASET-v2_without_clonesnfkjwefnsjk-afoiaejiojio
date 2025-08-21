//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1000

typedef struct process {
    char cmd[MAX_COMMAND_LENGTH];
    int pid;
    int status;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    while (num_processes < MAX_PROCESSES) {
        printf("Enter command to run (or type 'q' to quit): ");
        fgets(processes[num_processes].cmd, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(processes[num_processes].cmd, "q") == 0) {
            break;
        }

        processes[num_processes].pid = fork();

        if (processes[num_processes].pid == -1) {
            printf("Error forking process\n");
            exit(1);
        } else if (processes[num_processes].pid == 0) {
            execlp(processes[num_processes].cmd, processes[num_processes].cmd, NULL);
            exit(1);
        }

        num_processes++;
    }

    for (int i = 0; i < num_processes; i++) {
        waitpid(processes[i].pid, &processes[i].status, 0);
    }

    for (int i = 0; i < num_processes; i++) {
        printf("Process %d (%s) exited with status %d\n", processes[i].pid, processes[i].cmd, processes[i].status);
    }

    return 0;
}