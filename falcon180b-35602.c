//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[16];
    int pid;
    int ram_usage;
} Process;

int get_process_info(int pid, char name[16], int *ram_usage) {
    FILE *fp;
    char path[32];
    sprintf(path, "/proc/%d/status", pid);

    fp = fopen(path, "r");
    if (fp == NULL) {
        return -1;
    }

    char line[128];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line, "Name:%s", name);
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            *ram_usage = atoi(line + 8) / 1024;
        }
    }

    fclose(fp);
    return 0;
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        int pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(1);
        } else if (pid == 0) {
            exit(0);
        } else {
            char name[16];
            int ram_usage;

            if (get_process_info(pid, name, &ram_usage)!= 0) {
                continue;
            }

            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == pid) {
                    processes[i].ram_usage = ram_usage;
                    break;
                }
            }

            if (num_processes < MAX_PROCESSES) {
                strcpy(processes[num_processes].name, name);
                processes[num_processes].pid = pid;
                processes[num_processes].ram_usage = ram_usage;
                num_processes++;
            }
        }
    }

    printf("ID\tName\tRAM Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }

    return 0;
}