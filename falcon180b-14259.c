//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[16];
    unsigned long long rss;
} process_t;

int get_process_info(process_t *processes, int count) {
    FILE *fp;
    char line[1024];
    char *token;
    int i = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening /proc/self/status\n");
        return -1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ": ");
        if (token!= NULL && strcmp(token, "VmRSS") == 0) {
            processes[i].rss = strtoull(strtok(NULL, " "), NULL, 10);
            break;
        }
    }

    fclose(fp);

    return i + 1;
}

int main() {
    process_t processes[MAX_PROCESSES];
    int count = 0;
    int max_count = 0;
    char input[16];

    printf("RAM Usage Monitor\n");
    printf("Press 'q' to quit\n");

    while (1) {
        count = get_process_info(processes, count);

        if (count > max_count) {
            max_count = count;
        }

        printf("\nProcess ID\tName\t\tRSS\n");
        for (int i = 0; i < count; i++) {
            printf("%-6d\t%-14s\t%llu\n", processes[i].pid, processes[i].name, processes[i].rss);
        }

        printf("\nTotal Processes: %d\n", count);
        printf("Max Processes: %d\n", max_count);

        fflush(stdout);
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }
    }

    return 0;
}