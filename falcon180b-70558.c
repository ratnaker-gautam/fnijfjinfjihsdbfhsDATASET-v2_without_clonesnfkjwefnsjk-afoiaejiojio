//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MEGABYTE (1024 * 1024)
#define GIGABYTE (1024 * MEGABYTE)

typedef struct {
    char name[50];
    int id;
    int memory_usage;
} process;

void print_processes(process *processes, int num_processes) {
    printf("\nProcesses:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (ID: %d) - Memory Usage: %.2fMB\n", processes[i].name, processes[i].id, (double)processes[i].memory_usage / MEGABYTE);
    }
}

int main() {
    FILE *fp;
    char line[1024];
    process processes[100];
    int num_processes = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "VmSize:")!= NULL) {
            sscanf(line, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %d", &processes[num_processes].id);
            strcpy(processes[num_processes].name, "Main Process");
            processes[num_processes].memory_usage = atoi(line) * 1024;
            num_processes++;
        }
    }

    fclose(fp);

    fp = fopen("/proc/self/task/", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "VmSize:")!= NULL) {
            sscanf(line, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %d", &processes[num_processes].id);
            strcpy(processes[num_processes].name, "Child Process");
            processes[num_processes].memory_usage = atoi(line) * 1024;
            num_processes++;
        }
    }

    fclose(fp);

    print_processes(processes, num_processes);

    return 0;
}