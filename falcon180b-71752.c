//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int memory_usage;
} Process;

void get_processes(Process* processes, int num_processes) {
    FILE* file = fopen("/proc/self/status", "r");

    if (file == NULL) {
        printf("Error: could not open /proc/self/status\n");
        exit(1);
    }

    char line[1024];
    int i = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (i >= num_processes) {
            break;
        }

        char* token = strtok(line, ": ");
        while (token!= NULL) {
            if (strcmp(token, "VmSize") == 0) {
                processes[i].memory_usage = atoi(strtok(NULL, " ")) / 1024;
            } else if (strcmp(token, "Name") == 0) {
                strncpy(processes[i].name, strtok(NULL, " "), MAX_PROCESS_NAME_LENGTH - 1);
            }

            token = strtok(NULL, " ");
        }

        i++;
    }

    fclose(file);
}

void sort_processes(Process* processes, int num_processes) {
    for (int i = 0; i < num_processes - 1; i++) {
        for (int j = i + 1; j < num_processes; j++) {
            if (processes[j].memory_usage > processes[i].memory_usage) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

void print_processes(Process* processes, int num_processes) {
    printf("Process\t\tMemory Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s\t\t%d\n", processes[i].name, processes[i].memory_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    get_processes(processes, MAX_PROCESSES);
    num_processes = MAX_PROCESSES;

    sort_processes(processes, num_processes);
    print_processes(processes, num_processes);

    return 0;
}