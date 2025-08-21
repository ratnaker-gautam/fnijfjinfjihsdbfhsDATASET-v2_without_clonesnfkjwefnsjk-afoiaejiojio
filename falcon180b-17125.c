//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 50
#define MAX_PROCESS_PID_LEN 10
#define MAX_PROCESS_STATE_LEN 20

typedef struct {
    char name[MAX_PROCESS_NAME_LEN];
    char pid[MAX_PROCESS_PID_LEN];
    char state[MAX_PROCESS_STATE_LEN];
} process_t;

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    FILE *proc_file = fopen("/proc/self/status", "r");
    if (proc_file == NULL) {
        printf("Error: Failed to open /proc/self/status\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), proc_file)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            strcpy(processes[num_processes].name, line + sizeof("Name:"));
        } else if (strstr(line, "Pid:")!= NULL) {
            strcpy(processes[num_processes].pid, line + sizeof("Pid:"));
        } else if (strstr(line, "State:")!= NULL) {
            strcpy(processes[num_processes].state, line + sizeof("State:"));
        }

        num_processes++;
        if (num_processes >= MAX_PROCESSES) {
            break;
        }
    }

    fclose(proc_file);

    for (int i = 0; i < num_processes; i++) {
        printf("Process %d:\n", i + 1);
        printf("Name: %s\n", processes[i].name);
        printf("PID: %s\n", processes[i].pid);
        printf("State: %s\n\n", processes[i].state);
    }

    return 0;
}