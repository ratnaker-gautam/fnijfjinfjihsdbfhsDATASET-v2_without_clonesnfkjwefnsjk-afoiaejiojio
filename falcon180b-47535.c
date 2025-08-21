//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

void print_processes(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to execute or type 'q' to quit: ");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "q") == 0) {
            break;
        }

        pid_t pid = fork();
        if (pid == -1) {
            printf("Failed to fork\n");
            continue;
        } else if (pid == 0) {
            if (execlp(command, command, NULL) == -1) {
                printf("Failed to execute command\n");
                exit(1);
            }
        } else {
            waitpid(pid, &processes[num_processes].status, 0);
            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
            num_processes++;
        }
    }

    printf("\nProcesses:\n");
    print_processes(processes, num_processes);

    return 0;
}