//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 32

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
} Process;

void print_processes(Process processes[], int num_processes) {
    printf("PID\tName\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].name);
    }
}

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/status\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        while (token!= NULL) {
            if (strncmp(token, "Name:", 5) == 0) {
                strncpy(processes[num_processes].name, token + 5, MAX_PROCESS_NAME_LEN - 1);
                processes[num_processes].name[MAX_PROCESS_NAME_LEN - 1] = '\0';
            } else if (strncmp(token, "Pid:", 4) == 0) {
                processes[num_processes].pid = atoi(token + 4);
                num_processes++;
            }
            token = strtok(NULL, ":");
        }
    }

    fclose(fp);
    print_processes(processes, num_processes);

    return 0;
}