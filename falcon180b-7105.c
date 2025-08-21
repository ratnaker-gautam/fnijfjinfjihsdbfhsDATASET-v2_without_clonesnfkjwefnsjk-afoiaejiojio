//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PROCESSES 10

typedef struct {
    char name[16];
    int pid;
    int ram_usage;
} process_t;

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    FILE *file = fopen("/proc/self/status", "r");
    if (file == NULL) {
        printf("Error: could not open /proc/self/status\n");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "VmSize:")!= NULL) {
            int ram_usage = atoi(line) / 1024;
            processes[num_processes].ram_usage = ram_usage;
            strncpy(processes[num_processes].name, "self", sizeof(processes[num_processes].name));
            processes[num_processes].pid = getpid();
            num_processes++;
        }
    }

    fclose(file);

    while (1) {
        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].pid == 0) {
                break;
            }

            if (kill(processes[i].pid, 0) == -1) {
                printf("Process %s (PID %d) is no longer running\n", processes[i].name, processes[i].pid);
                processes[i].pid = 0;
            }
        }

        usleep(100000);
    }

    return 0;
}