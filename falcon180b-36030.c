//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_processes(process_t processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d %s %d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to run (or type 'q' to quit): ");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "q") == 0) {
            break;
        }

        pid_t pid = fork();
        if (pid == 0) {
            execlp(command, command, NULL);
            exit(1);
        } else if (pid == -1) {
            perror("fork");
        } else {
            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
            processes[num_processes].status = 0;
            num_processes++;
        }
    }

    print_processes(processes, num_processes);

    for (int i = 0; i < num_processes; i++) {
        waitpid(processes[i].pid, &processes[i].status, 0);
    }

    return 0;
}