//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_processes(process_t processes[], int num_processes) {
    printf("PID\tCOMMAND\tSTATUS\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        printf("Enter a command to run (or type 'q' to quit): ");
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
            processes[num_processes].pid = getpid();
            strcpy(processes[num_processes].command, command);
            execlp("/bin/sh", "sh", "-c", command, NULL);
            exit(EXIT_FAILURE);
        } else {
            processes[num_processes].pid = pid;
            strcpy(processes[num_processes].command, command);
            num_processes++;
        }
    }

    while (num_processes > 0) {
        int status;
        pid_t pid = waitpid(-1, &status, WNOHANG);

        if (pid == -1) {
            printf("Error waiting for process\n");
        } else if (pid > 0) {
            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == pid) {
                    processes[i].status = status;
                    num_processes--;
                    break;
                }
            }
        }
    }

    print_processes(processes, num_processes);

    return 0;
}