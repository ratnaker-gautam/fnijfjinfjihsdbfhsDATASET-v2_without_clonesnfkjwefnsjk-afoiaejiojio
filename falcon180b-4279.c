//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 20

typedef struct {
    char name[MAX_PROCESS_NAME];
    int pid;
    int ram_usage;
} Process;

int get_process_ram_usage(int pid) {
    FILE *fp;
    char filename[50];
    int usage = 0;

    sprintf(filename, "/proc/%d/statm", pid);

    if ((fp = fopen(filename, "r"))!= NULL) {
        fscanf(fp, "%*s %*s %*s %*s %*s %*s %d", &usage);
        fclose(fp);
    }

    return usage * (getpagesize() / 1024);
}

int compare_processes(const void *a, const void *b) {
    const Process *p1 = a;
    const Process *p2 = b;

    if (p1->ram_usage > p2->ram_usage) {
        return -1;
    } else if (p1->ram_usage < p2->ram_usage) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    int i;

    printf("RAM Usage Monitor\n");
    printf("--------------------\n");

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].ram_usage = 0;
    }

    while (1) {
        printf("\n");
        printf("Process Name\tPID\tRAM Usage (KB)\n");
        printf("-----------------------------------------------------\n");

        num_processes = 0;
        FILE *fp;
        char line[50];
        char *token;

        if ((fp = fopen("/proc/self/status", "r"))!= NULL) {
            while (fgets(line, sizeof(line), fp)!= NULL) {
                token = strtok(line, ":");
                if (token!= NULL && strcmp(token, "VmSize:") == 0) {
                    processes[num_processes].ram_usage = atoi(strtok(NULL, " ")) * 1024;
                    strncpy(processes[num_processes].name, "self", MAX_PROCESS_NAME);
                    processes[num_processes].pid = getpid();
                    num_processes++;
                }
            }

            fclose(fp);
        }

        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].ram_usage > 0) {
                printf("%-20s\t%-5d\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
            }
        }

        qsort(processes, num_processes, sizeof(Process), compare_processes);

        printf("\n");
        printf("Process Name\tPID\tRAM Usage (KB)\n");
        printf("-----------------------------------------------------\n");

        for (i = 0; i < num_processes; i++) {
            printf("%-20s\t%-5d\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
        }

        sleep(1);
    }

    return 0;
}