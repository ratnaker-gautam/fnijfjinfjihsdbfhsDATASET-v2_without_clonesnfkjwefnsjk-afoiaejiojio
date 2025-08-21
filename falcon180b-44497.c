//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 1024

typedef struct {
    char name[64];
    int pid;
    int cpu_usage;
    int memory_usage;
} Process;

void read_processes(Process *processes) {
    char path[64] = "/proc/";
    int i = 0;

    for (int j = 1; i < MAX_PROCESSES && j <= getpid(); j++) {
        sprintf(path + strlen(path), "%d/", j);
        if (access(path, F_OK) == 0) {
            FILE *fp = fopen(path, "r");
            if (fp!= NULL) {
                char line[128];
                while (fgets(line, sizeof(line), fp)!= NULL) {
                    if (strncmp(line, "Name:", 5) == 0) {
                        strncpy(processes[i].name, line + 6, sizeof(processes[i].name) - 1);
                        processes[i].name[sizeof(processes[i].name) - 1] = '\0';
                    } else if (strncmp(line, "Pid:", 4) == 0) {
                        processes[i].pid = atoi(line + 5);
                    } else if (strncmp(line, "CPU:", 4) == 0) {
                        processes[i].cpu_usage = atoi(line + 5);
                    } else if (strncmp(line, "Mem:", 4) == 0) {
                        processes[i].memory_usage = atoi(line + 5);
                    }
                }
                fclose(fp);
                i++;
            }
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    read_processes(processes);

    printf("Process ID | Process Name | CPU Usage (%) | Memory Usage (KB)\n");
    for (int i = 0; i < MAX_PROCESSES && processes[i].pid!= 0; i++) {
        printf("%5d | %s | %5d | %5d\n", processes[i].pid, processes[i].name, processes[i].cpu_usage, processes[i].memory_usage);
    }

    return 0;
}