//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 50

struct process {
    char name[20];
    int pid;
    int memory;
};

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];
    FILE *fp;
    char line[100];
    char *token;
    int i;

    // Open the process list file
    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open process list file.\n");
        return 1;
    }

    // Read the process list file
    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL)
            continue;
        if (strcmp(token, "VmSize") == 0) {
            token = strtok(NULL, " ");
            processes[num_processes].pid = getpid();
            strcpy(processes[num_processes].name, "Main Process");
            processes[num_processes].memory = atoi(token) / 1024; // Convert to KB
            num_processes++;
        }
    }

    // Close the process list file
    fclose(fp);

    // Print the process list
    printf("\nProcess List:\n");
    printf("-------------\n");
    for (i = 0; i < num_processes; i++) {
        printf("%d. %s (%d KB)\n", i + 1, processes[i].name, processes[i].memory);
    }

    // Monitor RAM usage
    while (1) {
        system("clear");
        printf("\nRAM Usage Monitor:\n");
        printf("-------------------\n");
        for (i = 0; i < num_processes; i++) {
            printf("%d. %s (%d KB)\n", i + 1, processes[i].name, processes[i].memory);
        }
        printf("\nPress Ctrl+C to exit.\n");
        sleep(5);
    }

    return 0;
}