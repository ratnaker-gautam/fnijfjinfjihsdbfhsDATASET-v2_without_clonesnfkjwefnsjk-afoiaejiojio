//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/time.h>
#endif

// Data structure to store memory usage information
typedef struct {
    uint64_t total_ram;
    uint64_t free_ram;
    uint64_t used_ram;
    uint64_t total_swap;
    uint64_t free_swap;
    uint64_t used_swap;
} memory_usage_t;

// Function to get memory usage information
bool get_memory_usage(memory_usage_t *memory_usage) {
    memset(memory_usage, 0, sizeof(memory_usage_t));

#ifdef _WIN32
    MEMORYSTATUSEX memory_status;
    memory_status.dwLength = sizeof(MEMORYSTATUSEX);
    if (!GlobalMemoryStatusEx(&memory_status)) {
        return false;
    }
    
    memory_usage->total_ram = memory_status.ullTotalPhys;
    memory_usage->free_ram = memory_status.ullAvailPhys;
    memory_usage->used_ram = memory_status.ullTotalPhys - memory_status.ullAvailPhys;
    memory_usage->total_swap = memory_status.ullTotalVirtual;
    memory_usage->free_swap = memory_status.ullAvailVirtual;
    memory_usage->used_swap = memory_status.ullTotalVirtual - memory_status.ullAvailVirtual;

#else
    FILE *proc_meminfo = fopen("/proc/meminfo", "r");
    if (proc_meminfo == NULL) {
        return false;
    }
    
    char line[1024];
    while (fgets(line, sizeof(line), proc_meminfo) != NULL) {
        if (strncmp(line, "MemTotal:", 9) == 0) {
            sscanf(line + 9, "%llu kB", &memory_usage->total_ram);
        } else if (strncmp(line, "MemFree:", 8) == 0) {
            sscanf(line + 8, "%llu kB", &memory_usage->free_ram);
        } else if (strncmp(line, "MemAvailable:", 13) == 0) {
            sscanf(line + 13, "%llu kB", &memory_usage->free_ram);
        } else if (strncmp(line, "SwapTotal:", 10) == 0) {
            sscanf(line + 10, "%llu kB", &memory_usage->total_swap);
        } else if (strncmp(line, "SwapFree:", 9) == 0) {
            sscanf(line + 9, "%llu kB", &memory_usage->free_swap);
        }
    }
    fclose(proc_meminfo);

    memory_usage->used_ram = memory_usage->total_ram - memory_usage->free_ram;
    memory_usage->used_swap = memory_usage->total_swap - memory_usage->free_swap;
#endif

    return true;
}

// Function to print memory usage information
void print_memory_usage(memory_usage_t *memory_usage) {
    printf("Total RAM: %.2f GB\n", (double)memory_usage->total_ram / (1024 * 1024 * 1024));
    printf("Free RAM: %.2f GB\n", (double)memory_usage->free_ram / (1024 * 1024 * 1024));
    printf("Used RAM: %.2f GB\n", (double)memory_usage->used_ram / (1024 * 1024 * 1024));
    printf("Total Swap: %.2f GB\n", (double)memory_usage->total_swap / (1024 * 1024 * 1024));
    printf("Free Swap: %.2f GB\n", (double)memory_usage->free_swap / (1024 * 1024 * 1024));
    printf("Used Swap: %.2f GB\n", (double)memory_usage->used_swap / (1024 * 1024 * 1024));
}

// Function to monitor memory usage
void monitor_memory_usage(double interval) {
    memory_usage_t memory_usage;
    
    while (true) {
        if (!get_memory_usage(&memory_usage)) {
            fprintf(stderr, "Error getting memory usage information\n");
            break;
        }
        
        print_memory_usage(&memory_usage);
        
#ifdef _WIN32
        Sleep(interval * 1000);
#else
        struct timespec ts;
        ts.tv_sec = interval;
        ts.tv_nsec = (interval - ts.tv_sec) * 1000000000;
        nanosleep(&ts, NULL);
#endif
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interval>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    double interval = atof(argv[1]);
    if (interval <= 0) {
        fprintf(stderr, "Error: interval must be greater than 0\n");
        return EXIT_FAILURE;
    }
    
    monitor_memory_usage(interval);
    
    return EXIT_SUCCESS;
}