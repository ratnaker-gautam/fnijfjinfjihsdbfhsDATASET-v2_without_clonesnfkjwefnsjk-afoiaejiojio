//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t* processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("PID: %d, Command: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;
    while (num_processes < MAX_PROCESSES) {
        printf("Enter a command to execute (or type 'exit' to stop): ");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        if (strcmp(command, "exit") == 0) {
            break;
        }
        pid_t pid = fork();
        if (pid == -1) {
            printf("Error: fork failed\n");
        } else if (pid == 0) {
            processes[num_processes].pid = getpid();
            strcpy(processes[num_processes].command, command);
            num_processes++;
            execlp("/bin/sh", "sh", "-c", command, NULL);
            printf("Error: execlp failed\n");
            exit(1);
        } else {
            waitpid(pid, NULL, 0);
        }
    }
    printf("Current running processes:\n");
    print_processes(processes, num_processes);
    return 0;
}