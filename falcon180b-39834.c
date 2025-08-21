//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024
#define PROCESS_NAME_LENGTH 16
#define PROCESS_COMMAND_LENGTH 64
#define PROCESS_STATE_LENGTH 8

typedef struct process {
    int pid;
    char name[PROCESS_NAME_LENGTH];
    char command[PROCESS_COMMAND_LENGTH];
    char state[PROCESS_STATE_LENGTH];
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tName\tCommand\tState\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%s\t%s\n", processes[i].pid, processes[i].name, processes[i].command, processes[i].state);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    FILE *procfile = fopen("/proc/self/task", "r");
    if (procfile == NULL) {
        printf("Error opening /proc/self/task\n");
        return 1;
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, procfile)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(processes[num_processes].name, line + 5, PROCESS_NAME_LENGTH - 1);
            processes[num_processes].name[PROCESS_NAME_LENGTH - 1] = '\0';
        } else if (strncmp(line, "State:", 6) == 0) {
            strncpy(processes[num_processes].state, line + 6, PROCESS_STATE_LENGTH - 1);
            processes[num_processes].state[PROCESS_STATE_LENGTH - 1] = '\0';
        } else if (strncmp(line, "FDSize:", 7) == 0) {
            sscanf(line, "FDSize: %d", &processes[num_processes].pid);
        }

        num_processes++;
        if (num_processes >= MAX_PROCESSES) {
            break;
        }
    }

    fclose(procfile);

    printf("Processes running on this system:\n");
    print_processes(processes, num_processes);

    return 0;
}