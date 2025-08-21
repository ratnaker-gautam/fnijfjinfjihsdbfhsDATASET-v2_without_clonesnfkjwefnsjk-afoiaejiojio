//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_PROCESSES 10

typedef struct {
    int pid;
    char name[20];
    int cpu_usage;
} process_t;

void get_processes(process_t processes[], int count) {
    char line[1024];
    FILE *fp;
    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Cannot open /proc/stat\n");
        exit(1);
    }
    fgets(line, sizeof(line), fp);
    fclose(fp);

    char *token = strtok(line, " ");
    while (token!= NULL) {
        if (count >= MAX_PROCESSES) {
            break;
        }
        int pid = atoi(token);
        sprintf(processes[count].name, "Process %d", pid);
        processes[count].pid = pid;
        processes[count].cpu_usage = 0;
        count++;
        token = strtok(NULL, " ");
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int count = 0;
    get_processes(processes, count);

    while (1) {
        sleep(1);
        get_processes(processes, count);

        for (int i = 0; i < count; i++) {
            char path[50];
            sprintf(path, "/proc/%d/stat", processes[i].pid);
            FILE *fp;
            fp = fopen(path, "r");
            if (fp == NULL) {
                continue;
            }
            char line[1024];
            fgets(line, sizeof(line), fp);
            fclose(fp);

            char *token = strtok(line, " ");
            while (token!= NULL) {
                if (strcmp(token, "cpu") == 0) {
                    token = strtok(NULL, " ");
                    int cpu_usage = atoi(token) + atoi(token+1) + atoi(token+2) + atoi(token+3);
                    processes[i].cpu_usage = cpu_usage;
                }
                token = strtok(NULL, " ");
            }
        }

        printf("\n");
        for (int i = 0; i < count; i++) {
            printf("%-20s %d%%\n", processes[i].name, processes[i].cpu_usage);
        }
    }

    return 0;
}