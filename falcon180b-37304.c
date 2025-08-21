//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 20

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int mem_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void read_processes() {
    FILE *fp;
    char line[1024];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening /proc/self/status\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        while (token!= NULL) {
            if (strcmp(token, "VmSize") == 0) {
                sscanf(token, "%*s %d", &processes[num_processes].mem_usage);
            }
            token = strtok(NULL, ":");
        }
        num_processes++;
    }

    fclose(fp);
}

void print_processes() {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%d %s %d\n", processes[i].pid, processes[i].name, processes[i].mem_usage);
    }
}

int main() {
    read_processes();
    print_processes();

    return 0;
}