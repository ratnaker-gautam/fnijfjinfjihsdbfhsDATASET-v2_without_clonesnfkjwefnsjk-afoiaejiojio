//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_PROCESS_NAME_LENGTH 100
#define MAX_PROCESS_ID_LENGTH 10

typedef struct {
    char process_name[MAX_PROCESS_NAME_LENGTH];
    char process_id[MAX_PROCESS_ID_LENGTH];
    int pid;
} process_t;

int main() {
    int num_processes = 0;
    process_t processes[100];

    // Get the number of processes running on the system
    FILE *fp = fopen("/proc/self/task", "r");
    if (fp == NULL) {
        printf("Error opening /proc/self/task\n");
        exit(1);
    }
    char *line = NULL;
    size_t len = 0;
    ssize_t read = 0;
    while ((read = getline(&line, &len, fp))!= -1) {
        num_processes++;
    }
    fclose(fp);

    // Get the process information for each process
    for (int i = 0; i < num_processes; i++) {
        sprintf(processes[i].process_name, "Process %d", i + 1);
        sprintf(processes[i].process_id, "%d", i + 1);
        processes[i].pid = fork();
        if (processes[i].pid == 0) {
            // Child process
            execlp("sleep", "sleep", "5", NULL);
            exit(1);
        } else if (processes[i].pid < 0) {
            printf("Error forking process %d\n", i + 1);
            exit(1);
        }
    }

    // Wait for all child processes to finish
    for (int i = 0; i < num_processes; i++) {
        int status;
        waitpid(processes[i].pid, &status, 0);
    }

    // Print the process information
    printf("Process Name\tPID\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s\t%d\n", processes[i].process_name, processes[i].pid);
    }

    return 0;
}