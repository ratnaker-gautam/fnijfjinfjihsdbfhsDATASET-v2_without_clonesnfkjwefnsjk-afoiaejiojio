//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process;

void print_processes(process *procs, int count) {
    printf("PID\tCOMMAND\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\n", procs[i].pid, procs[i].command);
    }
}

int main() {
    process procs[MAX_PROCESSES];
    int count = 0;

    FILE *fp;
    char line[MAX_COMMAND_LENGTH];

    fp = fopen("/proc/self/cmdline", "r");
    if (fp == NULL) {
        printf("Error: Cannot open /proc/self/cmdline\n");
        return 1;
    }

    fgets(line, MAX_COMMAND_LENGTH, fp);
    strcpy(procs[count].command, line);
    procs[count].pid = getpid();
    count++;

    fclose(fp);

    while (count < MAX_PROCESSES) {
        fp = fopen("/proc/self/task/*/cmdline", "r");
        if (fp == NULL) {
            printf("Error: Cannot open /proc/self/task/*/cmdline\n");
            return 1;
        }

        while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
            if (count >= MAX_PROCESSES) {
                printf("Error: Maximum processes reached\n");
                return 1;
            }

            int pid = atoi(line);
            strcpy(procs[count].command, line + strlen(line) - strlen("/proc/self/task/") + 1);
            procs[count].pid = pid;
            count++;
        }

        fclose(fp);
    }

    print_processes(procs, count);

    return 0;
}