//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 50

typedef struct {
    int pid;
    char process_name[MAX_PROCESS_NAME];
    int ram_usage;
} process;

void get_process_info(process* proc_array, int num_processes) {
    FILE* fp;
    char line[100];
    char* token;
    int i = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        if (token!= NULL) {
            strcpy(proc_array[i].process_name, token);
            i++;
        }
    }

    for (int j = 0; j < i; j++) {
        sprintf(line, "/proc/%d/status", proc_array[j].pid);
        fp = fopen(line, "r");
        if (fp == NULL) {
            printf("Error opening file\n");
            exit(1);
        }

        while (fgets(line, sizeof(line), fp)!= NULL) {
            token = strtok(line, ":");
            if (token!= NULL) {
                if (strcmp(token, "VmRSS") == 0) {
                    proc_array[j].ram_usage = atoi(strtok(NULL, " ")) * 1024;
                }
            }
        }

        fclose(fp);
    }
}

int compare_ram_usage(const void* a, const void* b) {
    process* proc1 = (process*)a;
    process* proc2 = (process*)b;

    if (proc1->ram_usage > proc2->ram_usage) {
        return -1;
    } else if (proc1->ram_usage < proc2->ram_usage) {
        return 1;
    } else {
        return 0;
    }
}

void print_process_info(process* proc_array, int num_processes) {
    qsort(proc_array, num_processes, sizeof(process), compare_ram_usage);

    for (int i = 0; i < num_processes; i++) {
        printf("%s\t%d KB\n", proc_array[i].process_name, proc_array[i].ram_usage);
    }
}

int main() {
    process proc_array[MAX_PROCESSES];
    int num_processes = 0;

    get_process_info(proc_array, MAX_PROCESSES);
    num_processes = sizeof(proc_array) / sizeof(process);

    print_process_info(proc_array, num_processes);

    return 0;
}