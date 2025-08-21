//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
};

void print_processes(struct process *processes, int num_processes) {
    printf("PID\tCOMMAND\tSTATUS\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            exit(1);
        } else if (pid == 0) {
            char command[MAX_COMMAND_LENGTH];
            sprintf(command, "ps -ef");

            dup2(0, 1);
            dup2(1, 2);

            execlp("/bin/sh", "sh", "-c", command, NULL);
            perror("execlp");
            exit(1);
        } else {
            int status;
            waitpid(pid, &status, WUNTRACED);

            if (WIFSTOPPED(status)) {
                processes[num_processes].pid = pid;
                processes[num_processes].status = status;
                strcpy(processes[num_processes].command, "Stopped");
                num_processes++;
            } else if (WIFEXITED(status)) {
                processes[num_processes].pid = pid;
                processes[num_processes].status = status;
                strcpy(processes[num_processes].command, "Exited");
                num_processes++;
            } else if (WIFSIGNALED(status)) {
                processes[num_processes].pid = pid;
                processes[num_processes].status = status;
                strcpy(processes[num_processes].command, "Signaled");
                num_processes++;
            }
        }
    }

    print_processes(processes, num_processes);

    return 0;
}