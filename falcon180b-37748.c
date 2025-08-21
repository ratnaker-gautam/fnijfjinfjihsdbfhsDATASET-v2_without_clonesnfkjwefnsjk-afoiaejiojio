//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 30

struct process {
    pid_t pid;
    char name[MAX_PROCESS_NAME];
    int cpu_percentage;
};

void read_processes(struct process *processes) {
    int count = 0;
    FILE *fp;
    char filename[50];
    sprintf(filename, "/proc/%d/stat", getpid());
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Unable to open file\n");
        exit(1);
    }
    while (fscanf(fp, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %d", &processes[count].cpu_percentage) == 1) {
        count++;
    }
    fclose(fp);
}

int main() {
    struct process processes[MAX_PROCESSES];
    int i, j, num_processes;
    char filename[50];
    sprintf(filename, "/proc/self/task/%d/children", getpid());
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        printf("Error: Unable to open file\n");
        exit(1);
    }
    num_processes = read(fd, processes, sizeof(struct process) * MAX_PROCESSES);
    close(fd);
    for (i = 0; i < num_processes; i++) {
        sprintf(processes[i].name, "Unknown");
        read_processes(&processes[i]);
    }
    printf("PID\tName\tCPU\n");
    for (i = 0; i < num_processes; i++) {
        printf("%d\t", processes[i].pid);
        for (j = 0; j < MAX_PROCESS_NAME; j++) {
            if (processes[i].name[j] == '\0') {
                break;
            }
            printf("%c", processes[i].name[j]);
        }
        printf("\t");
        printf("%d\n", processes[i].cpu_percentage);
    }
    return 0;
}