//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define BUFFER_SIZE 256

void get_cpu_usage() {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    printf("\nCPU Usage:\n");
    fp = popen("top -bn1 | grep 'Cpu(s)'", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return;
    }
    
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        printf("%s", buffer);
    }
    pclose(fp);
}

void get_memory_usage() {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    printf("\nMemory Usage:\n");
    fp = popen("free -h", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return;
    }
    
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        printf("%s", buffer);
    }
    pclose(fp);
}

void get_disk_space() {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    printf("\nDisk Space Usage:\n");
    fp = popen("df -h", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return;
    }

    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        printf("%s", buffer);
    }
    pclose(fp);
}

void get_running_processes() {
    char *processes[MAX_PROCESSES];
    int count = 0;

    printf("\nRunning Processes:\n");
    FILE *fp = popen("ps aux", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return;
    }

    char line[BUFFER_SIZE];
    while (fgets(line, sizeof(line) - 1, fp) != NULL) {
        if (count < MAX_PROCESSES) {
            processes[count] = strdup(line);  // Duplicate the line to store in array
            count++;
        }
    }
    pclose(fp);

    // Display process data
    for (int i = 0; i < count; i++) {
        printf("%s", processes[i]);
        free(processes[i]);  // Free allocated memory
    }
}

void show_report() {
    printf("System Resource Report\n");
    printf("=======================\n");

    get_cpu_usage();
    get_memory_usage();
    get_disk_space();
    get_running_processes();

    printf("\nReport generated successfully.\n");
}

int main() {
    show_report();
    return 0;
}