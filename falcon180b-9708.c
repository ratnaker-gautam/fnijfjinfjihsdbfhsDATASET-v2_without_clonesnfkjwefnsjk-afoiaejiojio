//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

#define BUFFER_SIZE 1024

typedef struct {
    char name[20];
    int pid;
    int ppid;
    int state;
    int cpu_time;
    int priority;
} process;

void read_processes(int fd, process *processes, int *count) {
    char buffer[BUFFER_SIZE];
    while (read(fd, buffer, BUFFER_SIZE) > 0) {
        int i = 0;
        char *token = strtok(buffer, " ");
        while (token!= NULL) {
            if (i == 0) {
                strcpy(processes[*count].name, token);
            } else if (i == 2) {
                processes[*count].pid = atoi(token);
            } else if (i == 3) {
                processes[*count].ppid = atoi(token);
            } else if (i == 5) {
                processes[*count].state = atoi(token);
            } else if (i == 6) {
                processes[*count].cpu_time = atoi(token);
            } else if (i == 7) {
                processes[*count].priority = atoi(token);
            }
            i++;
            token = strtok(NULL, " ");
        }
        (*count)++;
    }
}

void print_processes(int count, process *processes) {
    printf("Process ID\tParent ID\tState\tCPU Time\tPriority\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", processes[i].pid, processes[i].ppid, processes[i].state, processes[i].cpu_time, processes[i].priority);
    }
}

int main() {
    int fd;
    char path[100];
    sprintf(path, "/proc/%d", getpid());
    fd = open(path, O_RDONLY);
    if (fd == -1) {
        printf("Error: Failed to open process directory.\n");
        return 1;
    }
    process processes[100];
    int count = 0;
    read_processes(fd, processes, &count);
    print_processes(count, processes);
    close(fd);
    return 0;
}