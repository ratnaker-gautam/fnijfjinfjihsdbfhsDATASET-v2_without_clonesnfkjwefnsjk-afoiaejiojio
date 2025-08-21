//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 50

typedef struct process {
    char name[20];
    int pid;
    int memory_usage;
} Process;

void get_process_info(Process* process_list, int num_processes) {
    FILE* file = fopen("/proc/self/status", "r");
    if (file == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    char line[100];
    int i = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (i >= num_processes) {
            break;
        }

        char* token = strtok(line, ": ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "Name:") == 0) {
            strcpy(process_list[i].name, strtok(NULL, ": "));
        } else if (strcmp(token, "Pid:") == 0) {
            process_list[i].pid = atoi(strtok(NULL, ": "));
        } else if (strcmp(token, "VmSize:") == 0) {
            process_list[i].memory_usage = atoi(strtok(NULL, ": "));
        }

        i++;
    }

    fclose(file);
}

int main() {
    Process process_list[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        get_process_info(process_list, num_processes);
        num_processes += 1;
    }

    printf("Process Name\tPID\tMemory Usage\n");

    for (int i = 0; i < num_processes; i++) {
        printf("%s\t%d\t%d\n", process_list[i].name, process_list[i].pid, process_list[i].memory_usage);
    }

    return 0;
}