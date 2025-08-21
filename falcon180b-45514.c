//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t *processes, int num_processes) {
    printf("PID\tCOMMAND\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter a command to run or type 'q' to quit:\n");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "q") == 0) {
            break;
        }

        pid_t child_pid = fork();

        if (child_pid == 0) {
            // Child process
            execlp(command, command, NULL);
            exit(1);
        } else if (child_pid > 0) {
            // Parent process
            int status;
            waitpid(child_pid, &status, 0);

            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == child_pid) {
                    // Update the process with the new PID
                    processes[i].pid = child_pid;
                    break;
                }
            }

            num_processes++;
        } else {
            // Error forking
            perror("fork");
        }
    }

    print_processes(processes, num_processes);

    return 0;
}