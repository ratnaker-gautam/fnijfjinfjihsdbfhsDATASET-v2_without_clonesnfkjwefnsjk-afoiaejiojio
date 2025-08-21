//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_processes(process_t processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("PID: %d\tCommand: %s\tStatus: %d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    FILE *proc_file;
    char buffer[MAX_COMMAND_LENGTH];
    char status_buffer[10];
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    proc_file = fopen("/proc/self/status", "r");
    if (proc_file == NULL) {
        printf("Error opening /proc/self/status\n");
        return 1;
    }

    while (fgets(buffer, MAX_COMMAND_LENGTH, proc_file)!= NULL) {
        if (strncmp(buffer, "Name:", 5) == 0) {
            strcpy(processes[num_processes].command, buffer + 6);
        } else if (strncmp(buffer, "State:", 6) == 0) {
            sscanf(buffer + 7, "%s", status_buffer);
            processes[num_processes].status = atoi(status_buffer);
        }
    }

    fclose(proc_file);
    num_processes++;

    printf("Active processes:\n");
    print_processes(processes, num_processes);

    return 0;
}