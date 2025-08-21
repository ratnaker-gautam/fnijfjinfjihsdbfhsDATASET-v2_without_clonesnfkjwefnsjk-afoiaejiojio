//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LENGTH 256

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t processes[], int num_processes) {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command (or type 'list' to view processes): ");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "list") == 0) {
            print_processes(processes, num_processes);
        } else {
            pid_t pid = fork();

            if (pid == -1) {
                printf("Error forking process\n");
            } else if (pid == 0) {
                strncpy(processes[num_processes].command, input, MAX_COMMAND_LENGTH);
                processes[num_processes].pid = getpid();
                num_processes++;

                execlp("/bin/bash", "bash", "-c", input, NULL);
                perror("execlp");
                exit(1);
            } else {
                processes[num_processes].pid = pid;
                strncpy(processes[num_processes].command, input, MAX_COMMAND_LENGTH);
                num_processes++;
            }
        }
    }

    return 0;
}