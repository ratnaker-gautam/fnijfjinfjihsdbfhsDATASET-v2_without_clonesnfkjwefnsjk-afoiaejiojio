//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_PROCESSES 1024

struct process {
    char name[64];
    int pid;
    int ram_usage;
};

int num_processes = 0;
struct process processes[MAX_NUM_PROCESSES];

void add_process(char *name, int pid) {
    if (num_processes >= MAX_NUM_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, 63);
    processes[num_processes].pid = pid;
    processes[num_processes].ram_usage = 0;
    num_processes++;
}

void update_ram_usage(int pid, int ram_usage) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].ram_usage = ram_usage;
            break;
        }
    }
}

void print_ram_usage() {
    int i;

    printf("Process name\tPID\tRAM usage (KB)\n");

    for (i = 0; i < num_processes; i++) {
        printf("%s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    FILE *fp;
    char line[1024];
    char *name;
    char *state;
    int pid;
    int ram_usage;

    fp = fopen("/proc/self/status", "r");

    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            name = line + 6;
            while (*name!= '\n') {
                name++;
            }
            *name = '\0';
        } else if (strncmp(line, "State:", 6) == 0) {
            state = line + 7;
            while (*state!= '\n') {
                state++;
            }
            *state = '\0';

            if (strcmp(state, "S") == 0) {
                sscanf(line, "State: %*s %*s %*s %*s %d", &pid);
                add_process(name, pid);
            }
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            sscanf(line, "VmSize: %*s %d kB", &ram_usage);
            update_ram_usage(pid, ram_usage);
        }
    }

    fclose(fp);

    while (1) {
        sleep(5);
        print_ram_usage();
    }

    return 0;
}