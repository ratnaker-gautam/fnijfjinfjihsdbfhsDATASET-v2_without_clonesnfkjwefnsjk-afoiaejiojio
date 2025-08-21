//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/reg.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100
#define MAX_ARGS_LENGTH 100

struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    char args[MAX_ARGS_LENGTH];
    int status;
};

void print_processes(struct process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("PID: %d\n", processes[i].pid);
        printf("Command: %s\n", processes[i].command);
        printf("Args: %s\n", processes[i].args);
        printf("Status: %d\n\n", processes[i].status);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    printf("Process Viewer\n");

    while (num_processes < MAX_PROCESSES) {
        int pid = fork();

        if (pid == -1) {
            printf("Error forking\n");
            exit(1);
        } else if (pid == 0) {
            char command[MAX_COMMAND_LENGTH];
            char args[MAX_ARGS_LENGTH];

            memset(command, 0, MAX_COMMAND_LENGTH);
            memset(args, 0, MAX_ARGS_LENGTH);

            if (readlink("/proc/self/exe", command, MAX_COMMAND_LENGTH) < 0) {
                strcpy(command, "unknown");
            }

            int argc = 0;
            char *argv[MAX_ARGS_LENGTH];

            while ((argv[argc] = strtok(NULL, " "))!= NULL) {
                argc++;
            }

            for (int i = 0; i < argc; i++) {
                strncat(args, argv[i], MAX_ARGS_LENGTH - strlen(args) - 1);
                strncat(args, " ", MAX_ARGS_LENGTH - strlen(args) - 1);
            }

            processes[num_processes].pid = getpid();
            strcpy(processes[num_processes].command, command);
            strcpy(processes[num_processes].args, args);

            exit(0);
        } else {
            waitpid(pid, NULL, 0);
            num_processes++;
        }
    }

    print_processes(processes, num_processes);

    return 0;
}