//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_PROCESSES 10
#define MAX_NAME_LENGTH 20
#define MAX_TIME 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int boot_time;
    int priority;
} Process;

void initialize_processes(Process processes[], int count) {
    const char *names[MAX_PROCESSES] = { "Kernel", "Init", "Systemd", "Network", "Login", "Shell", "User", "Daemon", "Service", "Application" };
    for(int i = 0; i < count; i++) {
        strncpy(processes[i].name, names[i], MAX_NAME_LENGTH - 1);
        processes[i].boot_time = rand() % MAX_TIME + 1; // boot time between 1 and MAX_TIME
        processes[i].priority = rand() % 5 + 1; // priority between 1 and 5
    }
}

void display_processes(Process processes[], int count) {
    printf("Processes during boot:\n");
    printf("---------------------------------------------------\n");
    printf("| %-10s | Boot Time | Priority |\n", "Name");
    printf("---------------------------------------------------\n");
    for(int i = 0; i < count; i++) {
        printf("| %-10s |     %2d    |    %2d    |\n", processes[i].name, processes[i].boot_time, processes[i].priority);
    }
    printf("---------------------------------------------------\n");
}

void optimize_boot(Process processes[], int count) {
    Process temp;
    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if(processes[j].boot_time > processes[j + 1].boot_time) {
                temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

void simulate_boot(Process processes[], int count) {
    printf("Simulating Boot Process...\n");
    for(int i = 0; i < count; i++) {
        printf("Booting %s... ", processes[i].name);
        sleep(processes[i].boot_time);
        printf("Done (Time Taken: %d seconds)\n", processes[i].boot_time);
    }
    printf("All processes booted successfully!\n");
}

int main() {
    srand(time(NULL));
    Process processes[MAX_PROCESSES];
    int process_count = 10;

    initialize_processes(processes, process_count);
    display_processes(processes, process_count);
    
    optimize_boot(processes, process_count);
    
    printf("\nOptimized Boot Sequence:\n");
    display_processes(processes, process_count);
    
    simulate_boot(processes, process_count);

    return 0;
}