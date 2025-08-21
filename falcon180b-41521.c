//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define NUM_PROCESSES 5
#define PROCESS_NAME_LENGTH 100

typedef struct {
    int pid;
    char name[PROCESS_NAME_LENGTH];
    int cpu_usage;
} Process;

int get_cpu_usage(int pid) {
    char filename[20];
    snprintf(filename, sizeof(filename), "/proc/%d/stat", pid);
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }
    int cpu_usage = 0;
    while (fscanf(file, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %d", &cpu_usage) == 1) {
        // Do nothing
    }
    fclose(file);
    return cpu_usage;
}

int main() {
    Process processes[NUM_PROCESSES];
    for (int i = 0; i < NUM_PROCESSES; i++) {
        snprintf(processes[i].name, PROCESS_NAME_LENGTH, "Process %d", i + 1);
        processes[i].pid = fork();
        if (processes[i].pid == 0) {
            execlp("sleep", "sleep", "1", NULL);
            exit(1);
        } else if (processes[i].pid == -1) {
            printf("Failed to create process %s\n", processes[i].name);
            exit(1);
        }
    }
    while (1) {
        for (int i = 0; i < NUM_PROCESSES; i++) {
            processes[i].cpu_usage = get_cpu_usage(processes[i].pid);
        }
        printf("\n");
        for (int i = 0; i < NUM_PROCESSES; i++) {
            printf("Process %s: CPU usage %d%%\n", processes[i].name, processes[i].cpu_usage);
        }
        sleep(1);
    }
    return 0;
}