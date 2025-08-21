//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 100

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int memory;
} Process;

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    int i, j, num_processes = 0;
    Process processes[MAX_PROCESSES];

    // Open /proc/stat file
    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening /proc/stat\n");
        exit(1);
    }

    // Read header
    fgets(line, sizeof(line), fp);

    // Parse processes
    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }
        if (strcmp(token, "process") == 0) {
            num_processes++;
            if (num_processes >= MAX_PROCESSES) {
                break;
            }
        } else if (strcmp(token, "name") == 0) {
            processes[num_processes-1].name[0] = '\0';
        } else if (strcmp(token, "rss") == 0) {
            processes[num_processes-1].memory = atoi(token);
        } else if (strcmp(token, "cpu") == 0) {
            int cpu_count = 0;
            while ((token = strtok(NULL, " "))!= NULL) {
                cpu_count++;
            }
            processes[num_processes-1].pid = cpu_count;
        }
    }

    // Close file
    fclose(fp);

    // Print processes
    printf("Processes:\n");
    for (i = 0; i < num_processes; i++) {
        printf("%d: %s (%d KB)\n", processes[i].pid, processes[i].name, processes[i].memory/1024);
    }

    return 0;
}