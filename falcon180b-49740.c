//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 64

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int cpu_usage;
    int memory_usage;
} Process;

void get_process_info(Process *process) {
    FILE *fp;
    char filename[20];
    sprintf(filename, "/proc/%d/stat", process->pid);
    fp = fopen(filename, "r");
    if (fp) {
        fscanf(fp, "%*s %*s %*s %*s %*s %d %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %d %*s", &process->cpu_usage, &process->memory_usage);
        fclose(fp);
    } else {
        process->cpu_usage = 0;
        process->memory_usage = 0;
    }
}

int compare_processes(const void *a, const void *b) {
    const Process *p1 = a;
    const Process *p2 = b;
    if (p1->cpu_usage > p2->cpu_usage) {
        return -1;
    } else if (p1->cpu_usage < p2->cpu_usage) {
        return 1;
    } else {
        return 0;
    }
}

void print_processes(Process *processes, int num_processes) {
    qsort(processes, num_processes, sizeof(Process), compare_processes);
    printf("PID\tName\tCPU Usage\tMemory Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].cpu_usage, processes[i].memory_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    FILE *fp;
    char line[1024];
    fp = fopen("/proc/self/status", "r");
    if (fp) {
        while (fgets(line, sizeof(line), fp)) {
            if (strncmp(line, "Name:", 5) == 0) {
                strncpy(processes[num_processes].name, line + 6, MAX_PROCESS_NAME_LEN - 1);
                processes[num_processes].name[MAX_PROCESS_NAME_LEN - 1] = '\0';
            } else if (strncmp(line, "Pid:", 4) == 0) {
                processes[num_processes].pid = atoi(line + 5);
            }
        }
        fclose(fp);
        for (int i = 0; i < num_processes; i++) {
            get_process_info(&processes[i]);
        }
        print_processes(processes, num_processes);
    } else {
        printf("Error opening /proc/self/status\n");
    }
    return 0;
}