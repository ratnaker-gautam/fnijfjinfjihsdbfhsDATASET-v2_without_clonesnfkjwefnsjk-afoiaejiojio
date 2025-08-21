//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];
    char input_buffer[MAX_COMMAND_LENGTH];

    printf("Enter commands to run processes (type 'exit' to quit)\n");

    while (fgets(input_buffer, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        if (strcmp(input_buffer, "exit") == 0) {
            break;
        }

        char *command = strtok(input_buffer, " ");
        if (command == NULL) {
            continue;
        }

        processes[num_processes].pid = fork();
        if (processes[num_processes].pid == 0) {
            execlp(command, command, NULL);
            exit(1);
        } else if (processes[num_processes].pid < 0) {
            printf("Error forking process\n");
            continue;
        }

        num_processes++;
    }

    while (num_processes > 0) {
        int status;
        pid_t pid = waitpid(-1, &status, WNOHANG);

        if (pid == 0) {
            break;
        }

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].pid == pid) {
                processes[i].status = status;
                printf("Process %d exited with status %d\n", pid, status);
                num_processes--;
                break;
            }
        }
    }

    return 0;
}