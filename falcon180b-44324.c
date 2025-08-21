//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

void print_processes(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d - %s (%d)\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        printf("Child process terminated.\n");
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    signal(SIGCHLD, sigchld_handler);

    while (1) {
        char input[MAX_COMMAND_LENGTH];
        printf("Enter a command to run (or type 'exit' to quit): ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        pid_t pid = fork();

        if (pid == -1) {
            printf("Error forking process.\n");
            continue;
        } else if (pid == 0) {
            strcpy(processes[num_processes].command, input);
            processes[num_processes].pid = getpid();
            processes[num_processes].status = 0;
            num_processes++;

            execlp("/bin/sh", "sh", "-c", input, NULL);
            perror("execlp");
            exit(1);
        } else {
            strcpy(processes[num_processes].command, input);
            processes[num_processes].pid = pid;
            processes[num_processes].status = 0;
            num_processes++;
        }
    }

    print_processes(processes, num_processes);

    return 0;
}