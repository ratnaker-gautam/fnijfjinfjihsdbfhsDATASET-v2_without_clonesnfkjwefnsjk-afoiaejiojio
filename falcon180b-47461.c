//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[16];
    int ram_usage;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    FILE *fp;
    char line[1024];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Unable to open /proc/self/status.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        while (token!= NULL) {
            if (strcmp(token, "VmSize") == 0) {
                processes[num_processes].pid = getpid();
                strncpy(processes[num_processes].name, "Main Program", 16);
                processes[num_processes].ram_usage = atoi(token + strlen("VmSize: ")) / 1024; // Convert to KB
                num_processes++;
                break;
            }
            token = strtok(NULL, ":");
        }
    }

    fclose(fp);

    while (1) {
        system("clear");
        printf("RAM Usage Monitor\n\n");

        printf("Process\tPID\tRAM Usage (KB)\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
        }

        printf("\nPress any key to refresh...\n");
        getchar();
    }

    return 0;
}