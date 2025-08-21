//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 50
#define MAX_COMMAND_LENGTH 100

struct process {
    int pid;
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

    while (num_processes < MAX_PROCESSES) {
        int status;
        waitpid(-1, &status, WNOHANG);

        if (status == 0) {
            printf("No more processes\n");
            break;
        }

        int pid = status >> 8;
        char command[MAX_COMMAND_LENGTH];
        sprintf(command, "/proc/%d/cmdline", pid);

        FILE *fp = fopen(command, "r");
        if (fp == NULL) {
            printf("Error reading process command\n");
            continue;
        }

        fgets(command, MAX_COMMAND_LENGTH, fp);
        fclose(fp);

        strtok(command, "\0");
        strcpy(processes[num_processes].command, command);
        processes[num_processes].pid = pid;
        processes[num_processes].status = status;
        num_processes++;
    }

    print_processes(processes, num_processes);

    return 0;
}