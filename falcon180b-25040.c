//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100

struct process {
    pid_t pid;
    char name[16];
    int status;
};

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];

    FILE *proc_file = fopen("/proc/self/status", "r");
    if (proc_file == NULL) {
        printf("Error: could not open /proc/self/status\n");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), proc_file)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(processes[num_processes].name, line + 5, sizeof(processes[num_processes].name) - 1);
        }
        else if (strncmp(line, "State:", 6) == 0) {
            if (strcmp(line + 6, "R") == 0) {
                processes[num_processes].status = 'R';
            }
            else if (strcmp(line + 6, "S") == 0) {
                processes[num_processes].status = 'S';
            }
            else if (strcmp(line + 6, "D") == 0) {
                processes[num_processes].status = 'D';
            }
            else if (strcmp(line + 6, "Z") == 0) {
                processes[num_processes].status = 'Z';
            }
            else {
                processes[num_processes].status = '?';
            }
        }
        else if (strncmp(line, "Pid:", 4) == 0) {
            processes[num_processes].pid = atoi(line + 4);
            num_processes++;
            if (num_processes >= MAX_PROCESSES) {
                break;
            }
        }
    }

    fclose(proc_file);

    printf("PID\tName\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%c\n", processes[i].pid, processes[i].name, processes[i].status);
    }

    return 0;
}