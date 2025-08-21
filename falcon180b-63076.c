//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_PROCESSES 50
#define MAX_COMMAND_LENGTH 100

struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
};

void print_processes(struct process *processes, int num_processes) {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to execute (or type 'exit' to quit):\n");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "exit") == 0) {
            break;
        }

        pid_t pid = fork();
        if (pid == -1) {
            printf("Failed to fork\n");
            continue;
        }

        if (pid == 0) {
            processes[num_processes].pid = getpid();
            strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
            num_processes++;

            execlp(command, command, NULL);
            printf("Failed to execute command\n");
            exit(1);
        } else {
            int status;
            waitpid(pid, &status, 0);

            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
            processes[num_processes].status = status;
            num_processes++;
        }
    }

    print_processes(processes, num_processes);

    return 0;
}