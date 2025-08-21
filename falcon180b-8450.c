//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 80
#define MAX_PROCESS_ID_LENGTH 20

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    char id[MAX_PROCESS_ID_LENGTH];
    unsigned long long memory;
} Process;

int main() {
    FILE *fp;
    char line[256];
    char filename[MAX_PROCESS_NAME_LENGTH];
    char id[MAX_PROCESS_ID_LENGTH];
    char *token;
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    unsigned long long total_memory = 0;

    sprintf(filename, "/proc/self/status");
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open %s\n", filename);
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        while (token!= NULL) {
            if (strcmp(token, "VmSize") == 0) {
                sscanf(line, "%*s %*s %llu", &processes[num_processes].memory);
            } else if (strcmp(token, "Name") == 0) {
                strncpy(processes[num_processes].name, token, MAX_PROCESS_NAME_LENGTH - 1);
            } else if (strcmp(token, "Id") == 0) {
                strncpy(processes[num_processes].id, token, MAX_PROCESS_ID_LENGTH - 1);
            }
            token = strtok(NULL, ":");
            num_processes++;
        }
    }

    fclose(fp);

    printf("Process Name\tID\t\tMemory Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-80s\t%s\t\t%llu KB\n", processes[i].name, processes[i].id, processes[i].memory / 1024);
        total_memory += processes[i].memory;
    }

    printf("\nTotal Memory Usage: %llu KB\n", total_memory / 1024);

    return 0;
}