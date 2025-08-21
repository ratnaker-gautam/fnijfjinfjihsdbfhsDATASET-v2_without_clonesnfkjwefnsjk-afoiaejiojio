//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Structure to store process information
typedef struct Process {
    int pid;              // Process ID
    char name[50];        // Process name
    int ppid;             // Parent process ID
    int state;            // Process state (0: running, 1: sleeping, 2: stopped)
    int cpu_usage;        // CPU usage in percentage
    int memory_usage;     // Memory usage in KB
} Process;

// Function to compare processes by PID
int compare_processes(const void* a, const void* b) {
    const Process* process1 = (const Process*)a;
    const Process* process2 = (const Process*)b;

    return process1->pid - process2->pid;
}

int main() {
    // Initialize an array of processes
    Process processes[] = {
        {1, "init", 0, 0, 0, 0},
        {2, "systemd", 1, 0, 0, 0},
        {3, "bash", 2, 0, 0, 0},
        {4, "top", 3, 0, 0, 0},
        {5, "vim", 3, 0, 0, 0},
        {6, "firefox", 3, 0, 0, 0},
        {7, "chromium", 3, 0, 0, 0},
        {8, "libreoffice", 3, 0, 0, 0},
        {9, "vlc", 3, 0, 0, 0},
        {10, "steam", 3, 0, 0, 0}
    };

    // Get the number of processes
    int num_processes = sizeof(processes) / sizeof(processes[0]);

    // Sort the processes by PID
    qsort(processes, num_processes, sizeof(Process), compare_processes);

    // Print the header
    printf("PID\tName\t\tParent\tState\tCPU\tMemory\n");

    // Print the processes
    for (int i = 0; i < num_processes; i++) {
        Process* process = &processes[i];
        printf("%d\t%s\t\t%d\t%d\t%d%%\t%dKB\n", process->pid, process->name, process->ppid, process->state, process->cpu_usage, process->memory_usage);
    }

    return 0;
}