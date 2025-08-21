//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

typedef struct process {
    pid_t pid;
    char *name;
    char *state;
    unsigned long int cpu_time;
    unsigned long int memory;
} process_t;

int compare_processes(const void *a, const void *b) {
    process_t *process_a = (process_t *)a;
    process_t *process_b = (process_t *)b;

    return strcmp(process_a->name, process_b->name);
}

int main() {
    FILE *proc_file;
    char line[256];
    char *token;
    unsigned long int num_processes = 0;
    process_t *processes;

    // Open the /proc directory
    proc_file = fopen("/proc", "r");
    if (proc_file == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    // Count the number of processes
    while (fgets(line, sizeof(line), proc_file)) {
        if (line[0] >= '0' && line[0] <= '9') {
            num_processes++;
        }
    }

    // Allocate memory for the processes
    processes = malloc(sizeof(process_t) * num_processes);
    if (processes == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // Rewind the file pointer
    rewind(proc_file);

    // Read the process information
    unsigned long int i = 0;
    while (fgets(line, sizeof(line), proc_file)) {
        if (line[0] >= '0' && line[0] <= '9') {
            // Get the process ID
            token = strtok(line, " ");
            processes[i].pid = atoi(token);

            // Get the process name
            token = strtok(NULL, " ");
            processes[i].name = strdup(token);

            // Get the process state
            token = strtok(NULL, " ");
            processes[i].state = strdup(token);

            // Get the process CPU time
            token = strtok(NULL, " ");
            processes[i].cpu_time = strtoul(token, NULL, 10);

            // Get the process memory
            token = strtok(NULL, " ");
            processes[i].memory = strtoul(token, NULL, 10);

            i++;
        }
    }

    // Close the /proc directory
    fclose(proc_file);

    // Sort the processes by name
    qsort(processes, num_processes, sizeof(process_t), compare_processes);

    // Print the process information
    printf("%-10s %-20s %-5s %-10s %-10s\n", "PID", "Name", "State", "CPU Time", "Memory");
    for (i = 0; i < num_processes; i++) {
        printf("%-10d %-20s %-5s %-10lu %-10lu\n", processes[i].pid, processes[i].name, processes[i].state, processes[i].cpu_time, processes[i].memory);
    }

    // Free the memory allocated for the processes
    for (i = 0; i < num_processes; i++) {
        free(processes[i].name);
        free(processes[i].state);
    }
    free(processes);

    return 0;
}