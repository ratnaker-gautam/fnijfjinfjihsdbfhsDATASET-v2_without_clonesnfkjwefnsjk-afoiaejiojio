//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <fcntl.h>

#define BUF_SIZE 1024

typedef struct {
    int pid;
    char name[32];
    int ram_usage;
} process_t;

void get_processes(process_t *processes, int max_processes) {
    FILE *fp = fopen("/proc/self/status", "r");
    char line[BUF_SIZE];

    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/status\n");
        exit(1);
    }

    int count = 0;
    while (fgets(line, BUF_SIZE, fp)!= NULL) {
        if (strncmp(line, "VmSize:", 8) == 0) {
            sscanf(line, "VmSize: %d kB", &processes[count].ram_usage);
            processes[count].pid = getpid();
            strncpy(processes[count].name, "self", 32);
            count++;
        }
    }

    fclose(fp);

    if (count == 0) {
        printf("Error: Failed to read process data\n");
        exit(1);
    }
}

void sort_processes(process_t *processes, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (processes[j].ram_usage > processes[i].ram_usage) {
                process_t temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

void print_processes(process_t *processes, int count) {
    printf("PID\tName\tRAM Usage\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t%d kB\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }
}

int main(int argc, char **argv) {
    int max_processes = 10;
    process_t processes[max_processes];

    get_processes(processes, max_processes);
    sort_processes(processes, max_processes);
    print_processes(processes, max_processes);

    return 0;
}