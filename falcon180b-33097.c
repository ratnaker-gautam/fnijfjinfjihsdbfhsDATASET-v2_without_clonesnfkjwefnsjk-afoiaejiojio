//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tCOMMAND\tSTATUS\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to execute (or type 'q' to quit):\n");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "q") == 0) {
            break;
        }

        pid_t pid = fork();

        if (pid == -1) {
            printf("Error forking process\n");
            continue;
        } else if (pid == 0) {
            if (execvp(command, NULL) == -1) {
                printf("Error executing command\n");
                exit(1);
            }
        } else {
            int status;
            waitpid(pid, &status, 0);

            strcpy(processes[num_processes].command, command);
            processes[num_processes].pid = pid;
            processes[num_processes].status = status;

            num_processes++;
        }
    }

    printf("\nProcesses running:\n");
    print_processes(processes, num_processes);

    return 0;
}