//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define PROCESS_COUNT 10

typedef struct _Process {
    int pid;          // Process ID
    char *cmd;        // Command
    int status;       // Process status
} Process;

int main() {
    Process processes[PROCESS_COUNT];

    // Initialize processes
    for (int i = 0; i < PROCESS_COUNT; i++) {
        processes[i].pid = -1;
        processes[i].cmd = NULL;
        processes[i].status = -1;
    }

    // Get process information
    FILE *fp = fopen("/proc/", "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        int pid, status;
        char cmd[1024];

        sscanf(line, "%d %s %d", &pid, cmd, &status);

        // Store process information
        for (int i = 0; i < PROCESS_COUNT; i++) {
            if (processes[i].pid == -1) {
                processes[i].pid = pid;
                processes[i].cmd = strdup(cmd);
                processes[i].status = status;
                break;
            }
        }
    }

    fclose(fp);

    // Print process information
    printf("PID\tCMD\tSTATUS\n");
    for (int i = 0; i < PROCESS_COUNT; i++) {
        if (processes[i].pid != -1) {
            printf("%d\t%s\t%d\n", processes[i].pid, processes[i].cmd, processes[i].status);
        }
    }

    // Free allocated memory
    for (int i = 0; i < PROCESS_COUNT; i++) {
        if (processes[i].cmd != NULL) {
            free(processes[i].cmd);
        }
    }

    return EXIT_SUCCESS;
}