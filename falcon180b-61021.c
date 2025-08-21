//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 64

typedef struct {
    char name[MAX_PROCESS_NAME_LEN];
    int pid;
    unsigned long long rss;
} process_t;

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/status\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        while (token!= NULL) {
            if (strcmp(token, "VmRSS") == 0) {
                processes[num_processes].rss = atoll(strtok(NULL, "\n"));
            } else if (strcmp(token, "Name") == 0) {
                strncpy(processes[num_processes].name, strtok(NULL, "\n"), MAX_PROCESS_NAME_LEN - 1);
            }
            token = strtok(NULL, "\n");
        }
        num_processes++;
    }

    fclose(fp);

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/stat\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (strcmp(token, "rss") == 0) {
                printf("Total RAM usage: %llu bytes\n", atoll(strtok(NULL, " ")));
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Process\t\tPID\t\tRAM Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s\t\t%d\t\t%llu bytes\n", processes[i].name, processes[i].pid, processes[i].rss);
    }

    return 0;
}