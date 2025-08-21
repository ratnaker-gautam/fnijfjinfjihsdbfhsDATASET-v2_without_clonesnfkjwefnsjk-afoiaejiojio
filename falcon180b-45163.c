//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process_info {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_info_t;

void print_process_info(process_info_t *process_info, int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", process_info[i].pid, process_info[i].command);
    }
}

int main() {
    int num_processes = 0;
    process_info_t *process_info = malloc(MAX_PROCESSES * sizeof(process_info_t));

    if (process_info == NULL) {
        printf("Error: Failed to allocate memory for process info.\n");
        return 1;
    }

    FILE *fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/status.\n");
        free(process_info);
        return 1;
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(process_info[num_processes].command, line + 6);
        } else if (strncmp(line, "State:", 6) == 0) {
            if (strncmp(line + 7, "(running)", 8) == 0) {
                process_info[num_processes].pid = getpid();
                num_processes++;
            }
        }
    }

    fclose(fp);

    int status;
    while (waitpid(-1, &status, WNOHANG) > 0) {
        for (int i = 0; i < num_processes; i++) {
            if (process_info[i].pid == status) {
                process_info[i].pid = 0;
            }
        }
    }

    print_process_info(process_info, num_processes);

    free(process_info);

    return 0;
}