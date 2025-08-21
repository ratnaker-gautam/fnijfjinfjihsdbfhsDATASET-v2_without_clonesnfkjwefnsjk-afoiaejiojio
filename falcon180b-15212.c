//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t* processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("PID: %d, Command: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    while (num_processes < MAX_PROCESSES) {
        printf("Enter a command to run (or type 'exit' to quit): ");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        processes[num_processes].pid = fork();
        if (processes[num_processes].pid == -1) {
            perror("fork");
            exit(1);
        }

        if (processes[num_processes].pid == 0) {
            strcpy(processes[num_processes].command, input);
            execlp("/bin/sh", "sh", "-c", processes[num_processes].command, NULL);
            perror("execlp");
            exit(1);
        }

        num_processes++;
    }

    printf("Waiting for processes to finish...\n");
    for (int i = 0; i < num_processes; i++) {
        waitpid(processes[i].pid, NULL, 0);
    }

    printf("All processes finished.\n");

    return 0;
}