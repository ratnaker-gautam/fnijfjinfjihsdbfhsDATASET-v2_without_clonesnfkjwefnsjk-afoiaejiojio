//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Custom data structure for process information
typedef struct Process {
    pid_t pid;
    char *name;
    int state;
    int cpu_usage;
    int memory_usage;
} Process;

// Custom function to compare processes by CPU usage
int compare_cpu_usage(const void *a, const void *b) {
    const Process *process1 = (const Process *)a;
    const Process *process2 = (const Process *)b;
    return process2->cpu_usage - process1->cpu_usage;
}

// Custom function to print process information in a futuristic style
void print_process(const Process *process) {
    printf("*********************\n");
    printf("* Process ID: %d\n", process->pid);
    printf("* Process Name: %s\n", process->name);
    printf("* Process State: %s\n", process->state == 0 ? "Running" : "Stopped");
    printf("* CPU Usage: %d%%\n", process->cpu_usage);
    printf("* Memory Usage: %d MB\n", process->memory_usage);
    printf("*********************\n\n");
}

int main() {
    // Get the list of processes
    FILE *file = fopen("/proc", "r");
    if (file == NULL) {
        perror("Error opening /proc");
        return EXIT_FAILURE;
    }

    // Allocate memory for the array of processes
    int num_processes = 0;
    Process *processes = NULL;

    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Ignore lines that don't start with a number (not a process)
        if (line[0] < '0' || line[0] > '9') {
            continue;
        }

        // Parse the process information
        Process process;
        process.pid = atoi(line);
        process.name = NULL;
        process.state = 0;
        process.cpu_usage = 0;
        process.memory_usage = 0;

        char *status_file_path = malloc(strlen("/proc/") + strlen(line) + strlen("/status") + 1);
        sprintf(status_file_path, "/proc/%s/status", line);

        FILE *status_file = fopen(status_file_path, "r");
        if (status_file == NULL) {
            perror("Error opening status file");
            free(status_file_path);
            continue;
        }

        char *line_buffer = NULL;
        size_t line_buffer_size = 0;
        while (getline(&line_buffer, &line_buffer_size, status_file) != -1) {
            // Parse the process name
            if (strncmp(line_buffer, "Name:", 5) == 0) {
                char *name_start = line_buffer + 5;
                char *name_end = strchr(name_start, '\n');
                if (name_end != NULL) {
                    *name_end = '\0';
                }
                process.name = strdup(name_start);
            }

            // Parse the process state
            else if (strncmp(line_buffer, "State:", 6) == 0) {
                char *state_start = line_buffer + 6;
                if (state_start[0] == '(') {
                    state_start++;
                }
                char *state_end = strchr(state_start, ')');
                if (state_end != NULL) {
                    *state_end = '\0';
                }
                if (strcmp(state_start, "R") == 0) {
                    process.state = 0;
                } else if (strcmp(state_start, "S") == 0) {
                    process.state = 1;
                }
            }

            // Parse the CPU usage
            else if (strncmp(line_buffer, "CpuUsage:", 9) == 0) {
                char *cpu_usage_start = line_buffer + 9;
                char *cpu_usage_end = strchr(cpu_usage_start, ' ');
                if (cpu_usage_end != NULL) {
                    *cpu_usage_end = '\0';
                }
                process.cpu_usage = atoi(cpu_usage_start);
            }

            // Parse the memory usage
            else if (strncmp(line_buffer, "VmRSS:", 6) == 0) {
                char *memory_usage_start = line_buffer + 6;
                char *memory_usage_end = strchr(memory_usage_start, ' ');
                if (memory_usage_end != NULL) {
                    *memory_usage_end = '\0';
                }
                process.memory_usage = atoi(memory_usage_start) / 1024;
            }
        }

        free(status_file_path);
        fclose(status_file);
        free(line_buffer);

        // Add the process to the array
        processes = realloc(processes, (num_processes + 1) * sizeof(Process));
        processes[num_processes] = process;
        num_processes++;
    }

    fclose(file);

    // Sort the processes by CPU usage
    qsort(processes, num_processes, sizeof(Process), compare_cpu_usage);

    // Print the processes in a futuristic style
    printf("************************************\n");
    printf("* Welcome to the Neoteric Process Viewer *\n");
    printf("************************************\n\n");

    for (int i = 0; i < num_processes; i++) {
        print_process(&processes[i]);
    }

    // Free the allocated memory
    for (int i = 0; i < num_processes; i++) {
        free(processes[i].name);
    }
    free(processes);

    return EXIT_SUCCESS;
}