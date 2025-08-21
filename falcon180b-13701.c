//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct process {
    char name[20];
    int pid;
    int ram_usage;
} process_t;

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    // Initialize the process table
    for (int i = 0; i < MAX_PROCESSES; i++) {
        strcpy(processes[i].name, "Unknown");
        processes[i].pid = 0;
        processes[i].ram_usage = 0;
    }

    // Get the current process information
    FILE *fp = fopen("/proc/self/status", "r");
    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "VmSize")!= NULL) {
            sscanf(line, "VmSize: %*s %d kB", &processes[num_processes].ram_usage);
        }
    }
    fclose(fp);

    // Get the process ID
    char command[100];
    sprintf(command, "ps -p %d -o comm=", getpid());
    FILE *fp2 = popen(command, "r");
    fgets(processes[num_processes].name, sizeof(processes[num_processes].name), fp2);
    pclose(fp2);

    // Get the list of running processes
    char buffer[100000];
    sprintf(buffer, "ps -eo pid,comm --no-headers");
    fp2 = popen(buffer, "r");

    char *token = strtok(buffer, " ");
    while (token!= NULL) {
        if (num_processes >= MAX_PROCESSES) {
            break;
        }

        int pid = atoi(token);
        if (pid!= getpid()) {
            strcpy(processes[num_processes].name, "Unknown");
        } else {
            strcpy(processes[num_processes].name, processes[num_processes-1].name);
        }

        sprintf(command, "ps -p %d -o comm=", pid);
        fp2 = popen(command, "r");
        fgets(processes[num_processes].name, sizeof(processes[num_processes].name), fp2);
        pclose(fp2);

        processes[num_processes].pid = pid;
        processes[num_processes].ram_usage = 0;
        num_processes++;

        token = strtok(NULL, " ");
    }

    pclose(fp2);

    // Monitor the RAM usage
    while (1) {
        for (int i = 0; i < num_processes; i++) {
            sprintf(command, "ps -p %d -o rss=", processes[i].pid);
            fp2 = popen(command, "r");
            fscanf(fp2, "%d", &processes[i].ram_usage);
            pclose(fp2);

            printf("%-20s PID: %d RAM Usage: %d KB\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
        }

        sleep(1);
    }

    return 0;
}