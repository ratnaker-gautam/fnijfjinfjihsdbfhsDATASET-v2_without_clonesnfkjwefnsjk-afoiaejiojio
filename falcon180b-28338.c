//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/reg.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

typedef struct {
    pid_t pid;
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

    while (num_processes < MAX_PROCESSES) {
        pid_t pid = fork();
        if (pid == -1) {
            fprintf(stderr, "Fork failed.\n");
            exit(1);
        } else if (pid == 0) {
            // Child process
            char command[MAX_COMMAND_LENGTH];
            sprintf(command, "Process %d", getpid());
            processes[num_processes].pid = getpid();
            strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
            processes[num_processes].status = 0;
            exit(0);
        } else {
            // Parent process
            int status;
            waitpid(pid, &status, 0);
            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].command, "Process", MAX_COMMAND_LENGTH);
            processes[num_processes].status = status;
            num_processes++;
        }
    }

    print_processes(processes, num_processes);

    return 0;
}