//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: scientific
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

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

void print_processes(Process *processes, int count) {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int count = 0;

    while (1) {
        print_processes(processes, count);

        char input[MAX_COMMAND_LENGTH];
        printf("\nEnter a command to execute (or type 'exit' to quit): ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        pid_t pid = fork();

        if (pid == -1) {
            printf("Error forking process\n");
            continue;
        } else if (pid == 0) {
            processes[count].pid = getpid();
            strcpy(processes[count].command, input);
            execlp("/bin/bash", "bash", "-c", input, NULL);
            exit(1);
        } else {
            int status;
            waitpid(pid, &status, 0);
            processes[count].pid = pid;
            processes[count].status = status;
            count++;
        }
    }

    return 0;
}