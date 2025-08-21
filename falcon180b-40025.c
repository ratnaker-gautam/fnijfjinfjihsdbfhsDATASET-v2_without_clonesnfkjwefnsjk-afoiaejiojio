//Falcon-180B DATASET v1.0 Category: System administration ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 10

typedef struct process {
    pid_t pid;
    int fd[2]; // file descriptors for pipes
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    while (1) {
        printf("Enter command (or type 'exit' to quit): ");
        fflush(stdout);
        fgets(processes[num_processes].command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(processes[num_processes].command, "exit") == 0) {
            break;
        }

        processes[num_processes].pid = fork();

        if (processes[num_processes].pid == -1) {
            printf("Error forking process\n");
            exit(1);
        } else if (processes[num_processes].pid == 0) {
            // child process
            close(processes[num_processes].fd[0]); // close reading end of pipe
            dup2(processes[num_processes].fd[1], STDOUT_FILENO); // redirect stdout to writing end of pipe
            close(processes[num_processes].fd[1]); // close writing end of pipe
            execlp("/bin/bash", "bash", "-c", processes[num_processes].command, NULL);
            exit(1);
        } else {
            // parent process
            close(processes[num_processes].fd[1]); // close writing end of pipe
            processes[num_processes].fd[0] = open("/dev/null", O_RDONLY); // redirect reading end of pipe to /dev/null
            num_processes++;
        }
    }

    for (int i = 0; i < num_processes; i++) {
        waitpid(processes[i].pid, &processes[i].status, 0);
        close(processes[i].fd[0]);
    }

    return 0;
}