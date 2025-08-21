//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <sys/wait.h>

typedef struct {
    unsigned long long total;
    unsigned long long used;
    unsigned long long free;
} MemoryStats;

// Function to get memory usage statistics
void get_memory_stats(MemoryStats *stats) {
    struct statvfs buf;
    if (statvfs("/", &buf) == 0) {
        stats->total = (unsigned long long)buf.f_blocks * (unsigned long long)buf.f_frsize;
        stats->used = (unsigned long long)buf.f_blocks - (unsigned long long)buf.f_bfree;
        stats->free = (unsigned long long)buf.f_bfree * (unsigned long long)buf.f_frsize;
    }
}

// Function to print memory usage statistics
void print_memory_stats(MemoryStats stats) {
    printf("Total memory: %llu bytes\n", stats.total);
    printf("Used memory: %llu bytes\n", stats.used);
    printf("Free memory: %llu bytes\n", stats.free);
}

// Function to monitor RAM usage and print statistics every second
void monitor_ram_usage() {
    MemoryStats current_stats, previous_stats;
    get_memory_stats(&previous_stats);

    while (1) {
        sleep(1);
        get_memory_stats(&current_stats);

        if (current_stats.total!= previous_stats.total ||
            current_stats.used!= previous_stats.used ||
            current_stats.free!= previous_stats.free) {
            print_memory_stats(current_stats);
            previous_stats = current_stats;
        }
    }
}

int main() {
    printf("Starting RAM usage monitor...\n");
    monitor_ram_usage();

    return 0;
}