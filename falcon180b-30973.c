//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_processes(process_t *processes, int num_processes) {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        char input[MAX_COMMAND_LENGTH];
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        pid_t pid = fork();
        if (pid == -1) {
            printf("Error forking process\n");
            continue;
        } else if (pid == 0) {
            processes[num_processes].pid = getpid();
            strcpy(processes[num_processes].command, input);
            execlp("/bin/sh", "sh", "-c", input, NULL);
            exit(EXIT_FAILURE);
        } else {
            processes[num_processes].pid = pid;
            strcpy(processes[num_processes].command, input);
            num_processes++;
        }
    }

    for (int i = 0; i < num_processes; i++) {
        int status;
        waitpid(processes[i].pid, &status, WNOHANG);
        processes[i].status = status;
    }

    print_processes(processes, num_processes);

    return 0;
}