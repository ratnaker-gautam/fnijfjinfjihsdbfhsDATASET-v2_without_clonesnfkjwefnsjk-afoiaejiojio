//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
};

void print_processes(struct process *processes, int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    FILE *fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Failed to open /proc/self/status\n");
        return 1;
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(processes[num_processes].command, &line[6]);
            processes[num_processes].pid = getpid();
            num_processes++;
        }
    }

    fclose(fp);

    fp = fopen("/proc", "r");
    if (fp == NULL) {
        printf("Failed to open /proc\n");
        return 1;
    }

    char path[MAX_COMMAND_LENGTH];
    while (fgets(path, MAX_COMMAND_LENGTH, fp)!= NULL) {
        if (path[0]!= '.') {
            int pid = atoi(&path[1]);
            if (pid > 1) {
                sprintf(line, "/proc/%d/status", pid);
                FILE *child_fp = fopen(line, "r");
                if (child_fp!= NULL) {
                    while (fgets(line, MAX_COMMAND_LENGTH, child_fp)!= NULL) {
                        if (strncmp(line, "Name:", 5) == 0) {
                            strcpy(processes[num_processes].command, &line[6]);
                            processes[num_processes].pid = pid;
                            num_processes++;
                            break;
                        }
                    }
                    fclose(child_fp);
                }
            }
        }
    }

    fclose(fp);

    print_processes(processes, num_processes);

    return 0;
}