//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct process {
    char name[20];
    int pid;
    int ram_usage;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(char *name, int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes!\n");
        return;
    }

    Process *process = &processes[num_processes];
    strcpy(process->name, name);
    process->pid = pid;
    process->ram_usage = 0;

    num_processes++;
}

void update_ram_usage() {
    FILE *fp;
    char filename[50];
    char line[100];
    int i;

    for (i = 0; i < num_processes; i++) {
        sprintf(filename, "/proc/%d/status", processes[i].pid);

        fp = fopen(filename, "r");
        if (fp == NULL) {
            printf("Error: Process %s (PID %d) not found!\n", processes[i].name, processes[i].pid);
            continue;
        }

        while (fgets(line, sizeof(line), fp)!= NULL) {
            if (strstr(line, "VmSize:")!= NULL) {
                sscanf(line, "VmSize: %d kB", &processes[i].ram_usage);
                break;
            }
        }

        fclose(fp);
    }
}

void print_processes() {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%-20s %-6d %-10d KB\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    add_process("init", 1);
    add_process("bash", getpid());

    while (1) {
        update_ram_usage();
        print_processes();
        sleep(5);
    }

    return 0;
}