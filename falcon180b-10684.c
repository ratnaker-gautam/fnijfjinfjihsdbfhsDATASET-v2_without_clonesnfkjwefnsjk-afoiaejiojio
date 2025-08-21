//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define PID_FILE "/var/run/process_viewer.pid"

typedef struct {
    int pid;
    char name[16];
    int state;
    int ppid;
    int cpu_usage;
    int memory_usage;
} Process;

void main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];
    FILE *pid_file = fopen(PID_FILE, "r");

    if (pid_file == NULL) {
        printf("Error: Unable to open pid file.\n");
        return;
    }

    char line[1024];
    while (fgets(line, sizeof(line), pid_file)!= NULL) {
        int pid = atoi(line);
        if (kill(pid, 0) == 0) {
            strcpy(processes[num_processes].name, "");
            sprintf(processes[num_processes].name, "Process %d", pid);
            processes[num_processes].pid = pid;
            processes[num_processes].state = 0;
            processes[num_processes].ppid = 0;
            processes[num_processes].cpu_usage = 0;
            processes[num_processes].memory_usage = 0;
            num_processes++;
        }
    }

    fclose(pid_file);

    while (1) {
        printf("\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%-5d %-16s %-10d %-10d %-10d %-10d\n", processes[i].pid, processes[i].name, processes[i].state, processes[i].ppid, processes[i].cpu_usage, processes[i].memory_usage);
        }

        sleep(5);
    }
}