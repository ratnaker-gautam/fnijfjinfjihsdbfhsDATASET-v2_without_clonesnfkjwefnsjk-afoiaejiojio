//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

typedef struct process {
    char command[MAX_COMMAND_LENGTH];
    int pid;
    int status;
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to run (or type 'q' to quit): ");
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
            if (execlp(command, command, NULL) == -1) {
                printf("Error executing command\n");
                exit(1);
            }
        } else {
            processes[num_processes].pid = pid;
            strcpy(processes[num_processes].command, command);
            num_processes++;
        }
    }

    printf("Waiting for processes to finish...\n");
    for (int i = 0; i < num_processes; i++) {
        int status;
        waitpid(processes[i].pid, &status, 0);
        processes[i].status = status;
    }

    print_processes(processes, num_processes);

    return 0;
}