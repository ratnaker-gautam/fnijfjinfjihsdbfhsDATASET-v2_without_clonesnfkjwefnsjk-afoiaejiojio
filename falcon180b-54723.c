//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PROCESSES 1000
#define PROCESS_NAME_LENGTH 50

typedef struct {
    char name[PROCESS_NAME_LENGTH];
    unsigned int pid;
    unsigned long long int ram_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

unsigned long long int get_ram_usage(unsigned int pid) {
    FILE *fp;
    char filename[20];
    sprintf(filename, "/proc/%d/statm", pid);
    fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
    }
    unsigned long long int ram_usage = 0;
    fscanf(fp, "%*d %*d %*d %*d %*d %*d %llu", &ram_usage);
    fclose(fp);
    return ram_usage * (1024 / 4096);
}

void add_process(char *name, unsigned int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }
    strncpy(processes[num_processes].name, name, PROCESS_NAME_LENGTH);
    processes[num_processes].pid = pid;
    processes[num_processes].ram_usage = get_ram_usage(pid);
    num_processes++;
}

void update_processes() {
    for (int i = 0; i < num_processes; i++) {
        processes[i].ram_usage = get_ram_usage(processes[i].pid);
    }
}

void print_processes() {
    printf("Process Name\tPID\tRAM Usage (MB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-30s\t%d\t\t%10.2f\n", processes[i].name, processes[i].pid, processes[i].ram_usage / (1024 * 1024));
    }
}

int main() {
    add_process("RAM Usage Monitor", getpid());
    while (true) {
        update_processes();
        print_processes();
        sleep(1);
    }
    return 0;
}