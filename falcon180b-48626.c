//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 100

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME];
    int mem_usage;
} Process;

int get_process_info(int pid, char *name, int *mem_usage) {
    FILE *fp;
    char filename[20];
    sprintf(filename, "/proc/%d/status", pid);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(name, line + 6);
            name[strcspn(name, "\n")] = '\0';
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            *mem_usage = atoi(line + 8);
        }
    }

    fclose(fp);
    return 0;
}

int compare_processes(const void *a, const void *b) {
    const Process *p1 = a;
    const Process *p2 = b;

    if (p1->mem_usage > p2->mem_usage) {
        return -1;
    } else if (p1->mem_usage < p2->mem_usage) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    printf("RAM Usage Monitor\n");
    printf("--------------------\n");

    while (1) {
        num_processes = 0;

        printf("\n");
        system("clear");

        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (get_process_info(i, processes[i].name, &processes[i].mem_usage) == 0) {
                num_processes++;
            } else {
                strcpy(processes[i].name, "N/A");
                processes[i].mem_usage = 0;
            }
        }

        qsort(processes, num_processes, sizeof(Process), compare_processes);

        printf("PID\tName\tMemory Usage\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%d\t%s\t%d KB\n", processes[i].pid, processes[i].name, processes[i].mem_usage);
        }

        sleep(5);
    }

    return 0;
}