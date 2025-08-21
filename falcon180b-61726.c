//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>

#define MAX_PROCESSES 1024

typedef struct {
    char name[16];
    int pid;
    int cpu_usage;
} process_info_t;

void get_process_info(process_info_t *processes) {
    FILE *fp;
    char line[1024];
    char *pname, *ptok;
    int ppid, cpu_usage;
    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: Unable to open /proc/stat.\n");
        exit(1);
    }
    fgets(line, sizeof(line), fp); // Skip header line
    while (fgets(line, sizeof(line), fp)!= NULL) {
        ptok = strtok(line, " ");
        if (ptok == NULL)
            continue;
        pname = strtok(NULL, " ");
        if (pname == NULL)
            continue;
        sscanf(pname, "cpu%d", &ppid);
        sscanf(ptok, "%d", &cpu_usage);
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].pid == ppid) {
                strncpy(processes[i].name, pname, sizeof(processes[i].name));
                processes[i].cpu_usage = cpu_usage;
                break;
            }
        }
    }
    fclose(fp);
}

int main() {
    process_info_t processes[MAX_PROCESSES];
    memset(processes, 0, sizeof(processes));
    get_process_info(processes);
    printf("Process\tPID\tCPU Usage\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid > 0) {
            printf("%-16s\t%d\t\t%d%%\n", processes[i].name, processes[i].pid, processes[i].cpu_usage);
        }
    }
    return 0;
}