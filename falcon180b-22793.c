//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/utsname.h>

#define MAX_PROCESSES 100
#define BUFFER_SIZE 1024
#define LINE_SIZE 80

struct process {
    int pid;
    char name[LINE_SIZE];
};

void read_processes(struct process *processes) {
    FILE *fp;
    char line[BUFFER_SIZE];
    int count = 0;

    fp = fopen("/proc/self/task/", "r");
    if (fp == NULL) {
        printf("Error: Unable to open /proc/self/task/\n");
        exit(1);
    }

    while (fgets(line, BUFFER_SIZE, fp)!= NULL) {
        if (count >= MAX_PROCESSES) {
            printf("Error: Maximum number of processes reached\n");
            exit(1);
        }

        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        }

        strcpy(processes[count].name, line);
        processes[count].pid = atoi(line);
        count++;
    }

    fclose(fp);
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;
    char buffer[LINE_SIZE];

    read_processes(processes);

    printf("PID\tName\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].name);
    }

    return 0;
}