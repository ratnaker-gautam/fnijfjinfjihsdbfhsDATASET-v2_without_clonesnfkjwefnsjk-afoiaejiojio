//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 30

typedef struct process {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int ram_usage;
} Process;

void get_processes(Process* processes) {
    FILE* file = fopen("/proc/self/status", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    char line[100];
    int i = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (i >= MAX_PROCESSES) {
            break;
        }

        int j = 0;
        char* token = strtok(line, " ");
        while (token!= NULL) {
            if (j == 0) {
                strcpy(processes[i].name, token);
            } else if (j == 1) {
                processes[i].pid = atoi(token);
            } else if (j == 2) {
                processes[i].ram_usage = atoi(token);
            }
            j++;
            token = strtok(NULL, " ");
        }
        i++;
    }

    fclose(file);
}

void display_processes(Process* processes) {
    printf("Process Name\tPID\tRAM Usage (KB)\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].name[0]!= '\0') {
            printf("%s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];

    get_processes(processes);
    display_processes(processes);

    return 0;
}