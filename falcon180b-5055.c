//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 16

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int ram_usage;
} Process;

int main(int argc, char *argv[]) {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    FILE *fp;
    char line[1024];

    // Read the process list from /proc
    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "VmSize:")!= NULL) {
            processes[num_processes].pid = getpid();
            strncpy(processes[num_processes].name, argv[0], MAX_PROCESS_NAME_LENGTH);
            sscanf(line, "VmSize: %d kB", &processes[num_processes].ram_usage);
            num_processes++;
        }
    }

    fclose(fp);

    // Monitor RAM usage
    while (1) {
        sleep(5);

        fp = fopen("/proc/self/status", "r");
        if (fp == NULL) {
            printf("Error: Could not open /proc/self/status\n");
            exit(1);
        }

        int current_ram_usage = 0;

        while (fgets(line, sizeof(line), fp)!= NULL) {
            if (strstr(line, "VmSize:")!= NULL) {
                sscanf(line, "VmSize: %d kB", &current_ram_usage);
                break;
            }
        }

        fclose(fp);

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].pid == getpid()) {
                if (current_ram_usage > processes[i].ram_usage) {
                    printf("RAM usage increased from %d kB to %d kB\n", processes[i].ram_usage, current_ram_usage);
                } else if (current_ram_usage < processes[i].ram_usage) {
                    printf("RAM usage decreased from %d kB to %d kB\n", processes[i].ram_usage, current_ram_usage);
                }
            }
        }
    }

    return 0;
}