//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESS_NUM 100
#define MAX_PROCESS_NAME_LEN 20

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int ram_usage;
} Process;

int main() {
    Process processes[MAX_PROCESS_NUM];
    int num_processes = 0;

    FILE *fp;
    char line[1024];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: cannot open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "VmSize:", 7) == 0) {
            token = strtok(line, " ");
            int ram_usage = atoi(token);

            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == getpid()) {
                    processes[i].ram_usage = ram_usage;
                    break;
                }
            }
        }
    }

    fclose(fp);

    printf("Process\t\tRAM Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s\t\t%d\n", processes[i].name, processes[i].ram_usage);
    }

    return 0;
}