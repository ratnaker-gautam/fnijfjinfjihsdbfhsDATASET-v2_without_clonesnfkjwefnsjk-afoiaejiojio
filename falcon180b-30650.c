//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME 16

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME];
    int memory;
} process_t;

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;
    int total_memory = 0;

    // Open the process list file
    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open process list file.\n");
        return 1;
    }

    // Read the process list file
    while (fgets(line, sizeof(line), fp)!= NULL) {
        // Extract the process name and memory usage
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }
        if (strcmp(token, "Name:") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                continue;
            }
            strncpy(processes[num_processes].name, token, MAX_PROCESS_NAME);
        } else if (strcmp(token, "VmSize:") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                continue;
            }
            processes[num_processes].memory = atoi(token);
            total_memory += processes[num_processes].memory;
        }
    }

    // Close the process list file
    fclose(fp);

    // Print the process list
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s (%d bytes)\n", processes[i].pid, processes[i].name, processes[i].memory);
    }

    // Print the total memory usage
    printf("\nTotal memory usage: %d bytes\n", total_memory);

    return 0;
}