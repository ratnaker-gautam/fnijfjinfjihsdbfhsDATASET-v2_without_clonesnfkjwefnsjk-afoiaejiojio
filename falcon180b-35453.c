//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        char input[MAX_COMMAND_LENGTH];
        printf("Enter a command to run (or type 'exit' to quit): ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        pid_t pid = fork();
        if (pid == -1) {
            printf("Error: fork failed.\n");
            continue;
        }

        if (pid == 0) {
            strcpy(processes[num_processes].command, input);
            processes[num_processes].pid = getpid();
            num_processes++;
            execlp("/bin/sh", "sh", "-c", input, NULL);
            perror("execlp");
            exit(1);
        }

        int status;
        waitpid(pid, &status, 0);
    }

    print_processes(processes, num_processes);

    return 0;
}