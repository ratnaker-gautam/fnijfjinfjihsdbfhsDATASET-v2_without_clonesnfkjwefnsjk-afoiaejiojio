//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <pthread.h>

#define MAX_PROCESSES 1024

typedef struct {
    int pid;
    char name[256];
    long memory_usage; // in kilobytes
} Process;

void fetch_memory_usage(Process *processes, int *count) {
    FILE *fp;
    char path[256];
    int pid;
    char name[256];
    long memory;

    *count = 0;
    fp = popen("ps -eo pid,comm,%mem", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return;
    }

    // Skip the header line.
    fgets(path, sizeof(path), fp);

    while (fgets(path, sizeof(path), fp) != NULL) {
        sscanf(path, "%d %s %ld", &pid, name, &memory);
        processes[*count].pid = pid;
        strncpy(processes[*count].name, name, sizeof(processes[*count].name));
        processes[*count].memory_usage = memory; // Store in kilobytes
        (*count)++;
    }
    pclose(fp);
}

void display_memory_usage(Process *processes, int count) {
    printf("%-10s %-25s %-15s\n", "PID", "Process Name", "Memory Usage (KB)");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10d %-25s %-15ld\n", processes[i].pid, processes[i].name, processes[i].memory_usage);
    }
}

void *monitor_memory_usage(void *arg) {
    Process processes[MAX_PROCESSES];
    int count = 0;

    while (1) {
        memset(processes, 0, sizeof(processes));
        fetch_memory_usage(processes, &count);
        printf("\033[H\033[J"); // Clear the console
        display_memory_usage(processes, count);
        sleep(10); // Refresh every 10 seconds
    }

    return NULL;
}

int main() {
    pthread_t monitor_thread;

    printf("Starting RAM Usage Monitor...\n");
    if (pthread_create(&monitor_thread, NULL, monitor_memory_usage, NULL) != 0) {
        perror("Failed to create monitor thread");
        return -1;
    }

    // Keep the main thread alive
    pthread_join(monitor_thread, NULL);
    return 0;
}