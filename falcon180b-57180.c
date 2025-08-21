//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024


typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    char input_buffer[MAX_COMMAND_LENGTH];
    while (fgets(input_buffer, MAX_COMMAND_LENGTH, stdin)) {
        if (num_processes >= MAX_PROCESSES) {
            printf("Error: Too many processes.\n");
            break;
        }

        char *command = strtok(input_buffer, " ");
        if (command == NULL) {
            continue;
        }

        int pid = fork();
        if (pid == -1) {
            printf("Error: Fork failed.\n");
            continue;
        } else if (pid == 0) {
            if (execvp(command, NULL) == -1) {
                printf("Error: Exec failed.\n");
                exit(1);
            }
        } else {
            wait(NULL);
            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].command, input_buffer, MAX_COMMAND_LENGTH);
            num_processes++;
        }
    }

    print_processes(processes, num_processes);

    return 0;
}