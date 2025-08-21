//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 100
#define BUFFER_SIZE 1024

typedef struct {
    int pid;
    int status;
    char name[BUFFER_SIZE];
    int num_threads;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    // Get the list of all running processes
    FILE* f = fopen("/proc/self/task", "r");
    if (f == NULL) {
        printf("Error: Could not open /proc/self/task\n");
        exit(1);
    }

    char line[BUFFER_SIZE];
    while (fgets(line, BUFFER_SIZE, f)!= NULL) {
        if (num_processes >= MAX_PROCESSES) {
            printf("Error: Too many processes running\n");
            exit(1);
        }
        int pid = atoi(line);
        if (pid!= 0) { // Skip the current process
            char filename[BUFFER_SIZE];
            sprintf(filename, "/proc/%d/stat", pid);
            FILE* stat_file = fopen(filename, "r");
            if (stat_file == NULL) {
                printf("Error: Could not open %s\n", filename);
                exit(1);
            }

            char stat_line[BUFFER_SIZE];
            if (fgets(stat_line, BUFFER_SIZE, stat_file) == NULL) {
                printf("Error: Could not read %s\n", filename);
                exit(1);
            }

            char* name = strtok(stat_line, " ");
            strcpy(processes[num_processes].name, name);

            int status = atoi(strtok(NULL, " "));
            processes[num_processes].status = status;

            int num_threads = atoi(strtok(NULL, " "));
            processes[num_processes].num_threads = num_threads;

            fclose(stat_file);
            processes[num_processes].pid = pid;
            num_processes++;
        }
    }

    fclose(f);

    // Sort the processes by status
    for (int i = 0; i < num_processes - 1; i++) {
        for (int j = i + 1; j < num_processes; j++) {
            if (processes[i].status > processes[j].status) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }

    // Print the list of processes
    printf("PID\tName\tStatus\tNum Threads\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].status, processes[i].num_threads);
    }

    return 0;
}