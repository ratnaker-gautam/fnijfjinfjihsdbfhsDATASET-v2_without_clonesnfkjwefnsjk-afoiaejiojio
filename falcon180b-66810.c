//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int ram_usage;
} Process;

void initialize(Process* processes) {
    for(int i=0; i<MAX_PROCESSES; i++) {
        processes[i].ram_usage = 0;
        strcpy(processes[i].name, "");
        processes[i].pid = -1;
    }
}

void update_ram_usage(Process* processes, int pid, int ram_usage) {
    for(int i=0; i<MAX_PROCESSES; i++) {
        if(processes[i].pid == pid) {
            processes[i].ram_usage = ram_usage;
            return;
        }
    }
}

void print_process(Process process) {
    printf("Process Name: %s\n", process.name);
    printf("PID: %d\n", process.pid);
    printf("RAM Usage: %d\n", process.ram_usage);
}

void print_processes(Process* processes) {
    for(int i=0; i<MAX_PROCESSES; i++) {
        if(processes[i].ram_usage > 0) {
            print_process(processes[i]);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    initialize(processes);

    while(1) {
        system("ps aux | awk '{print $11,$2}' >> ram_usage.txt");
        FILE* file = fopen("ram_usage.txt", "r");
        char line[100];

        while(fgets(line, sizeof(line), file)) {
            int pid, ram_usage;
            sscanf(line, "%d %d", &pid, &ram_usage);
            update_ram_usage(processes, pid, ram_usage);
        }

        fclose(file);
        remove("ram_usage.txt");

        print_processes(processes);
        sleep(5);
    }

    return 0;
}