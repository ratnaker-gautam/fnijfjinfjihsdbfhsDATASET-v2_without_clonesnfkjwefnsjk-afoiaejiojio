//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_LINE_SIZE 1024

typedef struct process_info {
    pid_t pid;
    char name[MAX_LINE_SIZE];
    int cpu_usage;
} process_info_t;

int get_process_info(process_info_t *processes, int num_processes) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    int i = 0;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/stat!\n");
        return -1;
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (strstr(line, "cpu")!= NULL) {
            sscanf(line, "cpu %d %d %d %d", &processes[i].cpu_usage,
                   &processes[i].cpu_usage, &processes[i].cpu_usage,
                   &processes[i].cpu_usage);
            processes[i].pid = getpid();
            strcpy(processes[i].name, "CPU Usage Monitor");
            i++;
        }
    }

    fclose(fp);
    return i;
}

void print_processes(process_info_t *processes, int num_processes) {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%d. %s: %d\n", i + 1, processes[i].name,
               processes[i].cpu_usage);
    }
}

int main() {
    process_info_t processes[MAX_PROCESSES];
    int num_processes;

    num_processes = get_process_info(processes, MAX_PROCESSES);

    if (num_processes == -1) {
        return -1;
    }

    print_processes(processes, num_processes);

    return 0;
}