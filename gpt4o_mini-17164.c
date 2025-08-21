//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_MEMORY_INFO 10

typedef struct {
    char name[MAX_LINE_LENGTH];
    size_t size;
    size_t resident;
    size_t shared;
    size_t text;
    size_t data;
    size_t dirty;
} ProcessMemoryInfo;

void print_memory_info(ProcessMemoryInfo *info, int count) {
    printf("PID | %s | Size (kb) | Resident (kb) | Shared (kb) | Text (kb) | Data (kb) | Dirty (kb)\n", "Process Name");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-4d | %-20s | %-10zu | %-15zu | %-11zu | %-10zu | %-8zu | %-10zu\n", 
            i, info[i].name, info[i].size, info[i].resident, 
            info[i].shared, info[i].text, info[i].data, info[i].dirty);
    }
}

void parse_memory_info(ProcessMemoryInfo *info, int *count) {
    char line[MAX_LINE_LENGTH];
    FILE *file = popen("ps -eo pid,comm,vsz,rss,shm,text,data,dirty --sort=-rss", "r");
    if (file == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    // Skip the first line (header)
    fgets(line, sizeof(line), file);

    int idx = 0;
    while (fgets(line, sizeof(line), file) && idx < MAX_MEMORY_INFO) {
        sscanf(line, "%*s %s %zu %zu %zu %zu %zu %zu", 
            info[idx].name, &info[idx].size, &info[idx].resident, 
            &info[idx].shared, &info[idx].text, &info[idx].data, &info[idx].dirty);
        idx++;
    }
    *count = idx;

    pclose(file);
}

void display_memory_monitor() {
    ProcessMemoryInfo processes[MAX_MEMORY_INFO];
    int count;

    while (1) {
        printf("\nMemory Usage Monitor\n=========================\n");
        parse_memory_info(processes, &count);
        print_memory_info(processes, count);
        printf("\nPress Ctrl+C to stop monitor...\n");
        sleep(5); // Update every 5 seconds
    }
}

int main() {
    display_memory_monitor();
    return 0;
}