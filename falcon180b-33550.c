//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

void print_processes(Process processes[], int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter a command to execute (or type 'q' to quit):\n");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "q") == 0) {
            break;
        }

        pid_t pid = fork();

        if (pid == -1) {
            printf("Fork failed.\n");
        } else if (pid == 0) {
            processes[num_processes].pid = getpid();
            strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
            num_processes++;

            execlp("sh", "sh", "-c", command, NULL);

            printf("Error executing command.\n");
            exit(1);
        } else {
            int status;
            waitpid(pid, &status, 0);

            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == pid) {
                    processes[i].pid = 0;
                    break;
                }
            }
        }
    }

    print_processes(processes, num_processes);

    return 0;
}