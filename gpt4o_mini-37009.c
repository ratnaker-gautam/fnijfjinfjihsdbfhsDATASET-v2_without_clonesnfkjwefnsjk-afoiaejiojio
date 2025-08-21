//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/statvfs.h>
#include <sys/sysinfo.h>

void check_disk_usage(const char *path) {
    struct statvfs stat;
    
    if (statvfs(path, &stat) != 0) {
        perror("statvfs");
        return;
    }

    unsigned long total = stat.f_blocks * stat.f_frsize;
    unsigned long free = stat.f_bfree * stat.f_frsize;
    unsigned long used = total - free;

    printf("Disk Usage for %s:\n", path);
    printf("Total: %.2f GB\n", total / (1024.0 * 1024.0 * 1024.0));
    printf("Used: %.2f GB\n", used / (1024.0 * 1024.0 * 1024.0));
    printf("Free: %.2f GB\n", free / (1024.0 * 1024.0 * 1024.0));
    printf("\n");
}

void check_system_load() {
    struct sysinfo info;
    
    if (sysinfo(&info) != 0) {
        perror("sysinfo");
        return;
    }

    printf("System Load:\n");
    printf("Uptime: %ld days, %ld hours, %ld minutes\n", info.uptime / 86400, (info.uptime % 86400) / 3600, (info.uptime % 3600) / 60);
    printf("Total RAM: %.2f GB\n", info.totalram / (1024.0 * 1024.0 * 1024.0));
    printf("Free RAM: %.2f GB\n", info.freeram / (1024.0 * 1024.0 * 1024.0));
    printf("Number of Processes: %d\n", info.procs);
    printf("\n");
}

void display_running_processes() {
    char command[256];
    snprintf(command, sizeof(command), "ps -eo pid,comm,%mem,%cpu --sort=-%mem | head -n 11");

    printf("Top 10 Memory Consuming Processes:\n");
    int ret = system(command);
    if (ret == -1) {
        perror("system");
    }
    printf("\n");
}

int main() {
    char *path = "/";  // You can change this path based on your requirements
    
    printf("=== System Administration Utility ===\n\n");
    
    check_disk_usage(path);
    check_system_load();
    display_running_processes();

    printf("=== End of Utility ===\n");
    return 0;
}