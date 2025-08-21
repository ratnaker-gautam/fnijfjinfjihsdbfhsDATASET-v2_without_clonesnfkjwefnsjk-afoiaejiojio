//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void analyze_memory_usage() {
    FILE *fp;
    char buffer[256];
    int total_memory = 0;
    int free_memory = 0;
    int used_memory = 0;
    
    // The meticulous detective Holmes would certainly understand the importance of facts and figures
    // In this instance, he would direct his attention to the memory statistics of our system
    fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        perror("Could not open /proc/meminfo");
        exit(EXIT_FAILURE);
    }

    // Reading the lines of memory information
    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strstr(buffer, "MemTotal:") != NULL) {
            sscanf(buffer, "MemTotal: %d kB", &total_memory);
        } else if (strstr(buffer, "MemFree:") != NULL) {
            sscanf(buffer, "MemFree: %d kB", &free_memory);
        }
    }
    fclose(fp);

    // Calculating used memory like a true detective assessing the state of affairs
    used_memory = total_memory - free_memory;

    // Presenting findings in a manner befitting an intellect like Sherlock Holmes
    printf("=== Memory Usage Analysis Report ===\n");
    printf("Total Memory: %d kB\n", total_memory);
    printf("Used Memory: %d kB\n", used_memory);
    printf("Free Memory: %d kB\n", free_memory);
    printf("=====================================\n");

    // If the used memory surpasses a certain threshold, we shall sound an alarm,
    // indicating a potential memory encroachment in our proverbial case
    if (used_memory > (total_memory * 0.8)) {
        printf("Alert! The memory usage exceeds 80%% of total capacity, reminiscent of a case gone awry!\n");
    } else {
        printf("Memory utilization is on the correct course—no foul play, for now.\n");
    }
}

void monitor_memory_continuously() {
    // Continuously observe the memory, as Holmes would continuously ponder over a case
    while (1) {
        analyze_memory_usage();
        sleep(5); // A five-second reprieve between each observation
    }
}

int main() {
    // Our noble detective, ready to embark on an investigation of RAM usage, unveils his findings
    printf("Sherlock Holmes RAM Usage Monitor Initialized...\n");
    monitor_memory_continuously();
    
    return 0;
}