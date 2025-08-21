//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LEN 80

// Struct to hold process information
typedef struct {
    int pid;
    char command[MAX_COMMAND_LEN];
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    // Get list of running processes
    FILE *procfile = fopen("/proc/self/task/", "r");
    if (procfile == NULL) {
        printf("Error: could not open /proc/self/task/\n");
        exit(1);
    }

    char line[80];
    while (fgets(line, sizeof(line), procfile)!= NULL) {
        int pid = atoi(line);
        char path[80];
        sprintf(path, "/proc/%d/cmdline", pid);

        FILE *cmdfile = fopen(path, "r");
        if (cmdfile == NULL) {
            printf("Error: could not open /proc/%d/cmdline\n", pid);
            continue;
        }

        fgets(processes[num_processes].command, sizeof(processes[num_processes].command), cmdfile);
        processes[num_processes].pid = pid;
        num_processes++;

        fclose(cmdfile);
    }

    fclose(procfile);

    // Print process information
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }

    return 0;
}