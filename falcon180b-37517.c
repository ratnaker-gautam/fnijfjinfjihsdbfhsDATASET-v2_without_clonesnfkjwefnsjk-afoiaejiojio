//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LEN 100

typedef struct {
    int pid;
    char command[MAX_COMMAND_LEN];
} process_t;

void print_processes(process_t processes[], int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter a command to execute or type 'q' to quit:\n");
        char command[MAX_COMMAND_LEN];
        fgets(command, MAX_COMMAND_LEN, stdin);

        if (strcmp(command, "q") == 0) {
            break;
        }

        pid_t pid = fork();

        if (pid == 0) {
            // Child process
            if (num_processes >= MAX_PROCESSES) {
                printf("Maximum number of processes reached.\n");
                exit(1);
            }

            int status;
            waitpid(getppid(), &status, WUNTRACED);

            processes[num_processes].pid = getpid();
            strncpy(processes[num_processes].command, command, MAX_COMMAND_LEN - 1);
            processes[num_processes].command[MAX_COMMAND_LEN - 1] = '\0';

            num_processes++;

            execlp(command, command, NULL);
            perror("execlp");
            exit(1);
        } else if (pid == -1) {
            // Error forking
            perror("fork");
        } else {
            // Parent process
            int status;
            waitpid(pid, &status, WUNTRACED);
        }
    }

    print_processes(processes, num_processes);

    return 0;
}