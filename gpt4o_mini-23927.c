//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: visionary
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define PARTITIONS 5
#define MAX_DRIVES 3
#define MAX_PERF_MON 10

typedef struct {
    char name[30];
    unsigned long storage;
    unsigned long used;
    unsigned long speed;
    bool is_active;
} Drive;

typedef struct {
    Drive drives[MAX_DRIVES];
    int count;
} SystemDrives;

typedef struct {
    unsigned long boot_time;
    unsigned long load_time;
} PerformanceMetrics;

typedef struct {
    PerformanceMetrics metrics[MAX_PERF_MON];
    int index;
} PerformanceMonitor;

void initializeDrives(SystemDrives *system) {
    strcpy(system->drives[0].name, "SSD1");
    system->drives[0].storage = 500 * 1024 * 1024; // 500 GB
    system->drives[0].used = 150 * 1024 * 1024;   // 150 GB used
    system->drives[0].speed = 550;                // in MB/s
    system->drives[0].is_active = true;

    strcpy(system->drives[1].name, "HDD1");
    system->drives[1].storage = 1000 * 1024 * 1024; // 1 TB
    system->drives[1].used = 250 * 1024 * 1024;   // 250 GB used
    system->drives[1].speed = 100;                  // in MB/s
    system->drives[1].is_active = false;

    strcpy(system->drives[2].name, "SSD2");
    system->drives[2].storage = 250 * 1024 * 1024; // 250 GB
    system->drives[2].used = 100 * 1024 * 1024;   // 100 GB used
    system->drives[2].speed = 520;                  // in MB/s
    system->drives[2].is_active = true;

    system->count = 3;
}

void displayDriveInfo(SystemDrives system) {
    printf("Drive Information:\n");
    for (int i = 0; i < system.count; i++) {
        printf("Name: %s, Storage: %lu GB, Used: %lu GB, Speed: %lu MB/s, Active: %s\n",
               system.drives[i].name,
               system.drives[i].storage / (1024 * 1024),
               system.drives[i].used / (1024 * 1024),
               system.drives[i].speed,
               system.drives[i].is_active ? "Yes" : "No");
    }
}

unsigned long mockBootSequence(SystemDrives *system) {
    unsigned long start_time = time(NULL);
    for (int i = 0; i < system->count; i++) {
        if (system->drives[i].is_active) {
            sleep(1); // Simulate time taken by drive to boot
        }
    }
    return time(NULL) - start_time;
}

void logPerformance(PerformanceMonitor *monitor, unsigned long boot_time) {
    if (monitor->index < MAX_PERF_MON) {
        monitor->metrics[monitor->index].boot_time = boot_time;
        monitor->metrics[monitor->index].load_time = boot_time + 2; // Mock load time
        monitor->index++;
    }
}

void displayPerformanceMetrics(PerformanceMonitor monitor) {
    printf("Performance Metrics:\n");
    for (int i = 0; i < monitor.index; i++) {
        printf("Boot Time: %lu seconds, Load Time: %lu seconds\n",
               monitor.metrics[i].boot_time,
               monitor.metrics[i].load_time);
    }
}

int main() {
    SystemDrives system;
    PerformanceMonitor monitor;
    monitor.index = 0;

    initializeDrives(&system);
    displayDriveInfo(system);

    unsigned long boot_time = mockBootSequence(&system);
    logPerformance(&monitor, boot_time);

    displayPerformanceMetrics(monitor);

    return 0;
}