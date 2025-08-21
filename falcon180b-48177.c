//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024
#define DELIM " "

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

void print_processes(Process processes[], int num_processes) {
    printf("PID\tCOMMAND\tSTATUS\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter command to start process or type 'q' to quit: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        int pid = fork();

        if (pid == -1) {
            printf("Error forking process\n");
            continue;
        } else if (pid == 0) {
            int status;
            if (execvp(input, NULL) == -1) {
                printf("Error executing process\n");
                exit(1);
            }
        } else {
            int status;
            waitpid(pid, &status, 0);

            strcpy(processes[num_processes].command, input);
            processes[num_processes].pid = pid;
            processes[num_processes].status = status;

            num_processes++;
        }
    }

    print_processes(processes, num_processes);

    return 0;
}