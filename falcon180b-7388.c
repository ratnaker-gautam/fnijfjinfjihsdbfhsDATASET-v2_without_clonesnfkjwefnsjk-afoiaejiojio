//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    FILE *procfile = fopen("/proc/self/status", "r");
    if (procfile == NULL) {
        printf("Error: could not open /proc/self/status\n");
        exit(1);
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, procfile)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            char *name = strchr(line, ':') + 1;
            strncpy(processes[num_processes].command, name, MAX_COMMAND_LENGTH - 1);
            processes[num_processes].command[MAX_COMMAND_LENGTH - 1] = '\0';
            processes[num_processes].pid = getpid();
            num_processes++;
        }
    }

    fclose(procfile);

    printf("Current process:\n");
    printf("PID: %d\n", processes[0].pid);
    printf("Command: %s\n", processes[0].command);

    printf("\nChild processes:\n");
    for (int i = 1; i < num_processes; i++) {
        printf("PID: %d\n", processes[i].pid);
        printf("Command: %s\n", processes[i].command);
    }

    return 0;
}