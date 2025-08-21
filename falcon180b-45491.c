//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
};

void read_processes(struct process *processes) {
    char procfile[20] = "/proc/";
    int i = 0;
    while (i < MAX_PROCESSES) {
        sprintf(procfile + strlen(procfile), "%d", i);
        FILE *fp = fopen(procfile, "r");
        if (fp == NULL) {
            break;
        }
        char line[MAX_COMMAND_LENGTH];
        fgets(line, MAX_COMMAND_LENGTH, fp);
        fclose(fp);
        if (strlen(line) > 0) {
            processes[i].pid = atoi(procfile);
            strncpy(processes[i].command, line, MAX_COMMAND_LENGTH - 1);
            processes[i].command[MAX_COMMAND_LENGTH - 1] = '\0';
            i++;
        }
    }
}

void print_processes(struct process *processes, int num_processes) {
    printf("PID\tCOMMAND\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main(int argc, char **argv) {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    read_processes(processes);
    num_processes = 0;

    while (1) {
        print_processes(processes, num_processes);
        sleep(5);
        read_processes(processes);
        num_processes = 0;
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].pid > 0) {
                num_processes++;
            }
        }
    }

    return 0;
}