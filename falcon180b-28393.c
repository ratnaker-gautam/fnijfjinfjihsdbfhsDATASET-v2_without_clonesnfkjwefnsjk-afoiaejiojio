//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 16

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    double cpu_usage;
} Process;

void get_process_info(int pid, char *name, double *cpu_usage) {
    char path[50];
    sprintf(path, "/proc/%d/stat", pid);
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("Error: Process not found.\n");
        exit(1);
    }
    int count = fscanf(file, "%*s %*s %*s %*s %*s %*s %ld %*s %*s %*s %*s %*s", &cpu_usage);
    fclose(file);
    if (count!= 1) {
        printf("Error: Could not read CPU usage.\n");
        exit(1);
    }
    strcpy(name, "");
    sprintf(path, "/proc/%d/cmdline", pid);
    file = fopen(path, "r");
    if (file!= NULL) {
        char buffer[MAX_PROCESS_NAME_LENGTH];
        fgets(buffer, MAX_PROCESS_NAME_LENGTH, file);
        strcpy(name, buffer);
        fclose(file);
    }
}

void update_process_info(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        get_process_info(processes[i].pid, processes[i].name, &processes[i].cpu_usage);
    }
}

void print_process_info(Process *processes, int num_processes) {
    printf("PID\tName\tCPU Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%.2f%%\n", processes[i].pid, processes[i].name, processes[i].cpu_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    FILE *file = fopen("/proc/stat", "r");
    if (file == NULL) {
        printf("Error: Could not open /proc/stat.\n");
        exit(1);
    }
    int count = fscanf(file, "cpu %*s %ld %*s %*s %*s", &num_processes);
    fclose(file);

    for (int i = 0; i < num_processes; i++) {
        get_process_info(i, processes[i].name, &processes[i].cpu_usage);
    }

    while (1) {
        update_process_info(processes, num_processes);
        print_process_info(processes, num_processes);
        sleep(1);
    }

    return 0;
}