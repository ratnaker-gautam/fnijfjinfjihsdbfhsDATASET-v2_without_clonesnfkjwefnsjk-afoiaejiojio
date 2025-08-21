//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 64

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    unsigned long long rss;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void read_processes() {
    FILE *fp;
    char line[1024];
    char *token;
    Process *p;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "VmRSS:", 7) == 0) {
            token = strtok(line, " ");
            p = &processes[num_processes];
            p->pid = getpid();
            strncpy(p->name, "self", MAX_PROCESS_NAME_LENGTH);
            p->rss = strtoull(token, NULL, 10);
            num_processes++;
        }
    }

    fclose(fp);
}

void print_processes() {
    int i;
    unsigned long long total_rss = 0;

    printf("PID\tName\tRSS\n");
    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%llu\n", processes[i].pid, processes[i].name, processes[i].rss);
        total_rss += processes[i].rss;
    }

    printf("\nTotal RSS: %llu\n", total_rss);
}

int main() {
    read_processes();
    print_processes();

    return 0;
}