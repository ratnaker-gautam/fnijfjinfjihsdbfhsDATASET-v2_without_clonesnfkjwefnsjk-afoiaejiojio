//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

struct process {
    char name[20];
    int pid;
    int ram_usage;
};

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];

    // Initialize the process list
    strcpy(processes[num_processes].name, "Idle Process");
    processes[num_processes].pid = 0;
    processes[num_processes].ram_usage = 0;
    num_processes++;

    // Add some sample processes
    strcpy(processes[num_processes].name, "Firefox");
    processes[num_processes].pid = 1234;
    processes[num_processes].ram_usage = 500000;
    num_processes++;

    strcpy(processes[num_processes].name, "Chrome");
    processes[num_processes].pid = 5678;
    processes[num_processes].ram_usage = 700000;
    num_processes++;

    strcpy(processes[num_processes].name, "VS Code");
    processes[num_processes].pid = 9012;
    processes[num_processes].ram_usage = 300000;
    num_processes++;

    int total_ram_usage = 0;

    // Print the initial RAM usage
    printf("Initial RAM usage:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (PID %d) is using %d KB of RAM\n", processes[i].name, processes[i].pid, processes[i].ram_usage / 1024);
        total_ram_usage += processes[i].ram_usage;
    }
    printf("\nTotal RAM usage: %d KB\n\n", total_ram_usage / 1024);

    // Monitor RAM usage every 5 seconds
    while (1) {
        sleep(5);

        int current_ram_usage = 0;

        // Update RAM usage for each process
        for (int i = 0; i < num_processes; i++) {
            processes[i].ram_usage = (processes[i].ram_usage * 9) / 10;
            current_ram_usage += processes[i].ram_usage;
        }

        // Print the current RAM usage
        printf("Current RAM usage:\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%s (PID %d) is using %d KB of RAM\n", processes[i].name, processes[i].pid, processes[i].ram_usage / 1024);
        }
        printf("\nTotal RAM usage: %d KB\n\n", current_ram_usage / 1024);
    }

    return 0;
}