//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LENGTH 50

struct process {
    pid_t pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    long int memory;
};

void get_process_name(pid_t pid, char* name) {
    char path[1024];
    snprintf(path, 1024, "/proc/%d/cmdline", pid);
    FILE* file = fopen(path, "r");
    if (file) {
        fgets(name, MAX_PROCESS_NAME_LENGTH, file);
        fclose(file);
    } else {
        strncpy(name, "unknown", MAX_PROCESS_NAME_LENGTH);
    }
}

void get_processes(struct process* processes, int* num_processes) {
    FILE* file = fopen("/proc/self/status", "r");
    if (file) {
        char line[1024];
        while (fgets(line, 1024, file)) {
            if (strncmp(line, "VmSize:", 7) == 0) {
                long int memory = atol(line + 7) * getpagesize();
                struct process* process = &processes[*num_processes];
                process->pid = getpid();
                process->memory = memory;
                get_process_name(getpid(), process->name);
                (*num_processes)++;
            }
        }
        fclose(file);
    }
}

void print_processes(struct process* processes, int num_processes) {
    printf("PID\tName\tMemory\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%ld\n", processes[i].pid, processes[i].name, processes[i].memory);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    get_processes(processes, &num_processes);
    print_processes(processes, num_processes);

    return 0;
}